// Copyright (C) 2026  Mikołaj Staliński <mikistal45@gmail.com>
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "FAT.hpp"
#include "FATFSInfo.hpp"
#include "../../String.hpp"

namespace MathLib {
    FAT::FAT(ByteDevice& disk) : PhysicalFileSystem(disk), type(Type::None) {
        if (!disk.ReadPositioned<FATBootSector>(bootSector, 0) || !bootSector.IsValid()) return;
        if (bootSector.sectorsPerFAT) {
            if (!bootSector.ebr.IsValid()) return;
            sectorsPerFAT = bootSector.sectorsPerFAT;
            size_t rootSectors = sizeof(FATDirectoryEntry) * bootSector.rootDirectoryEntries;
            if (rootSectors % bootSector.bytesPerSector) rootSectors += bootSector.bytesPerSector - rootSectors % bootSector.bytesPerSector;
            rootSectors /= bootSector.bytesPerSector;
            root = bootSector.reservedSectors + sectorsPerFAT * bootSector.fatCount;
            dataSection = root + rootSectors;
            const uint32_t clusters = (bootSector.GetSectorCount() - dataSection) / bootSector.sectorsPerCluster;
            type = clusters < 0xff5 ? Type::FAT12 : Type::FAT16;
            return;
        }
        if (!bootSector.ebr32.IsValid()) return;
        sectorsPerFAT = bootSector.ebr32.sectorsPerFAT;
        dataSection = bootSector.reservedSectors + sectorsPerFAT * bootSector.fatCount;
        if (bootSector.ebr32.fsInfoCluster && bootSector.ebr32.fsInfoCluster != UINT16_MAX) {
            FATFSInfo info;
            if (!disk.ReadPositioned<FATFSInfo>(info, ClusterToSector(bootSector.ebr32.fsInfoCluster) * bootSector.bytesPerSector)) return;
        }
        type = Type::FAT32;
        root = ClusterToSector(bootSector.ebr32.rootCluster);
    }
    bool FAT::IsValid(void) const {
        return type != Type::None;
    }
    size_t FAT::ClusterToSector(size_t cluster) const {
        return (cluster - 2) * bootSector.sectorsPerCluster + dataSection;
    }
    uint32_t FAT::GetNextCluster(size_t cluster, uint8_t fat) const {
        if (fat >= bootSector.fatCount) return UINT32_MAX;
        uint32_t index;
        switch (type) {
            case Type::FAT12: {
                index = cluster * 3 / 2;
                break;
            }
            case Type::FAT16: {
                index = cluster * 2;
                break;
            }
            case Type::FAT32: {
                index = cluster * 4;
                break;
            }
            default: return UINT32_MAX;
        }
        uint32_t ret;
        if (!disk.ReadPositioned<uint32_t>(ret, bootSector.reservedSectors + fat * bootSector.sectorsPerFAT + index)) return UINT32_MAX;
        switch (type) {
            case Type::FAT12: {
                ret = *(uint16_t*)&ret;
                ret = cluster % 2 ? ret >> 4 : ret & 0xfff;
                return ret < 0xff7 ? ret : UINT32_MAX;
            }
            case Type::FAT16: {
                ret = *(uint16_t*)&ret;
                return ret < 0xfff7 ? ret : UINT32_MAX;
            }
            case Type::FAT32: {
                ret &= 0xfffffff;
                return ret < 0xffffff7 ? ret : UINT32_MAX;
            }
            default: return UINT32_MAX;
        }
    }
    bool FAT::Create(void) {
        // TODO:
        return false;
    }
    Expected<FATDirectoryEntry> FAT::GetDirectoryEntry(const Sequence<char>& path) {
        size_t sector = root;
        uint32_t cluster;
        FATDirectoryEntry prev;
        prev.name[0] = '\0';
        if (type == Type::FAT32) {
            cluster = bootSector.ebr32.rootCluster;
            prev.SetCluster(cluster);
            prev.name[0] = '/';
        }
        const Array<String> split = Split(path, '/'_M, false);
        if (split.IsEmpty()) return prev;
        for (const Sequence<char>& name : split) {
            while (true) {
                size_t size = sizeof(FATDirectoryEntry) * bootSector.rootDirectoryEntries;
                if (prev.name[0]) {
                    size = bootSector.bytesPerSector * bootSector.sectorsPerCluster;
                    if (cluster == UINT32_MAX) return Expected<FATDirectoryEntry>();
                    sector = ClusterToSector(cluster);
                    cluster = GetNextCluster(cluster, 0);
                }
                uint8_t buffer[size];
                if (!disk.ReadPositionedBuffer(buffer, size, sector * bootSector.bytesPerSector)) return Expected<FATDirectoryEntry>();
                bool found = false;
                for (size_t i = 0; i < size; i += sizeof(FATDirectoryEntry)) {
                    const FATDirectoryEntry* entry = (const FATDirectoryEntry*)&buffer[i];
                    if (!entry->name[0]) break;
                    if (entry->name[0] == FATDirectoryEntry::unusedEntry) continue;
                    if (!entry->IsLongFileName()) {
                        if (name == entry->GetName()) {
                            prev = *entry;
                            cluster = prev.GetCluster();
                            found = true;
                            break;
                        }
                    }
                }
                if (found) break;
                if (!prev.name[0]) return Expected<FATDirectoryEntry>();
            }
        }
        return prev;
    }
    size_t FAT::OpenInternal(const Sequence<char>& path, OpenMode mode) {
        const Expected<FATDirectoryEntry> entry = GetDirectoryEntry(path);
        if (!entry.HasValue()) return SIZE_MAX;
        const FATFile ret = FATFile(entry.Get().GetCluster(), entry.Get().size, mode != OpenMode::Read);
        const size_t size = files.GetSize();
        for (size_t i = 0; i < size; i++) {
            if (files.At(i).free) {
                files.At(i) = ret;
                return i;
            }
        }
        return files.Add(ret) ? size : SIZE_MAX;
    }
    bool FAT::Close(size_t file) {
        if (file >= files.GetSize() || files.At(file).free) return false;
        files.At(file).free = true;
        return true;
    }
    size_t FAT::Read(size_t file, void* buffer, size_t size, size_t position) {
        return (file < files.GetSize() && !files.At(file).free) ? disk.ReadPositionedSizedBuffer(buffer, files.At(file).size < size + position ? files.At(file).size - position : size, ClusterToSector(files.At(file).cluster) * bootSector.bytesPerSector + position) : 0;
    }
    size_t FAT::Write(size_t file, const void* buffer, size_t size, size_t position) {
        // TODO: Resize file
        return (file < files.GetSize() && !files.At(file).free) ? disk.WritePositionedSizedBuffer(buffer, files.At(file).size < size + position ? files.At(file).size - position : size, ClusterToSector(files.At(file).cluster) * bootSector.bytesPerSector + position) : 0;
    }
    size_t FAT::GetSize(size_t file) {
        return (file < files.GetSize() && !files.At(file).free) ? files.At(file).size : 0;
    }
    Array<FileInfo> FAT::ReadDirectory(const Sequence<char>& path) {
        if (path.IsEmpty() && type != Type::FAT32) {
            const size_t size = sizeof(FATDirectoryEntry) * bootSector.rootDirectoryEntries;
            uint8_t buffer[size];
            if (!disk.ReadPositionedBuffer(buffer, size, root * bootSector.bytesPerSector)) return Array<FileInfo>();
            Array<FileInfo> ret;
            for (size_t i = 0; i < size; i += sizeof(FATDirectoryEntry)) {
                const FATDirectoryEntry* entry = (const FATDirectoryEntry*)&buffer[i];
                if (!entry->name[0]) break;
                if (entry->name[0] == FATDirectoryEntry::unusedEntry) continue;
                if (!entry->IsLongFileName() && entry->name[0] != '.' && !entry->volumeID && !ret.Add(FileInfo(entry->directory ? FileInfo::Type::Directory : FileInfo::Type::File, entry->GetName()))) return Array<FileInfo>();
            }
            return ret;
        }
        const Expected<FATDirectoryEntry> entry = GetDirectoryEntry(path);
        if (!entry.HasValue()) return Array<FileInfo>();
        const size_t size = bootSector.bytesPerSector * bootSector.sectorsPerCluster;
        uint8_t buffer[size];
        uint32_t cluster = entry.Get().GetCluster();
        Array<FileInfo> ret;
        while (cluster != UINT32_MAX) {
            const size_t sector = ClusterToSector(cluster);
            cluster = GetNextCluster(cluster, 0);
            if (!disk.ReadPositionedBuffer(buffer, size, sector * bootSector.bytesPerSector)) return Array<FileInfo>();
            for (size_t i = 0; i < size; i += sizeof(FATDirectoryEntry)) {
                const FATDirectoryEntry* entry = (const FATDirectoryEntry*)&buffer[i];
                if (!entry->name[0]) return ret;
                if (entry->name[0] == FATDirectoryEntry::unusedEntry) continue;
                if (!entry->IsLongFileName() && entry->name[0] != '.' && !entry->volumeID && !ret.Add(FileInfo(entry->directory ? FileInfo::Type::Directory : FileInfo::Type::File, entry->GetName()))) return Array<FileInfo>();
            }
        }
        return ret;
    }
    bool FAT::CreateDirectory(const Sequence<char>& path, bool overwrite) {
        // TODO:
        (void)path;
        (void)overwrite;
        return false;
    }
}