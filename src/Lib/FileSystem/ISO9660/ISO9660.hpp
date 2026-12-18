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

#ifndef MathLib_FileSystem_ISO9660_H
#define MathLib_FileSystem_ISO9660_H
#include "ISO9660File.hpp"
#include "../PhysicalFileSystem.hpp"
#include "ISO9660PrimaryVolumeDescriptor.hpp"

namespace MathLib {
    // TODO: Add extensions like SUSP, Rock Ridge, El Torito, Joilet, Romeo, etc.
    struct ISO9660 : PhysicalFileSystem {
        static constexpr size_t blockSize = 2048;
        ISO9660(ByteDevice& disk);
        [[nodiscard]] virtual bool IsValid(void) const override;
        [[nodiscard]] virtual bool Create(void) override;
        [[nodiscard]] virtual size_t OpenInternal(const Sequence<char>& path, OpenMode mode) override;
        [[nodiscard]] virtual bool Close(size_t file) override;
        [[nodiscard]] virtual size_t Read(size_t file, void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t Write(size_t file, const void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t GetSize(size_t file) override;
        [[nodiscard]] virtual Array<FileInfo> ReadDirectory(const Sequence<char>& path) override;
        [[nodiscard]] virtual bool CreateDirectory(const Sequence<char>& path, bool overwrite) override;

        private:
        [[nodiscard]] bool ReadDirectoryEntry(const ISO9660DirectoryEntry& parent, const Function<bool, const ISO9660DirectoryEntry*>& function);
        [[nodiscard]] Expected<ISO9660DirectoryEntry> GetDirectoryEntry(const Sequence<char>& path);

        ISO9660PrimaryVolumeDescriptor pvd;
        Array<ISO9660File> files;
    };
}

#endif