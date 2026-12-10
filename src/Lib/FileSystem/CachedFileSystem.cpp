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

#include "CachedFileSystem.hpp"

namespace MathLib {
    CachedFileSystem::CachedFileSystem(FileSystem& cache, FileSystem& target) : cache(cache), target(target) {}
    bool CachedFileSystem::IsValid(void) const {
        return cache.IsValid() && target.IsValid();
    }
    size_t CachedFileSystem::OpenInternal(const Sequence<char>& path, OpenMode mode) {
        if (mode == OpenMode::Write) return cache.OpenInternal(path, mode);
        const size_t tmp = cache.OpenInternal(path, mode);
        if (tmp != SIZE_MAX) return tmp;
        do {
            File src = target.Open(path, OpenMode::Read);
            File dst = cache.Open(path, OpenMode::Write);
            if (!src.CopyTo(dst)) return SIZE_MAX;
        } while (false);
        return cache.OpenInternal(path, mode);
    }
    bool CachedFileSystem::Close(size_t file) {
        return cache.Close(file);
    }
    size_t CachedFileSystem::Read(size_t file, void* buffer, size_t size, size_t position) {
        return cache.Read(file, buffer, size, position);
    }
    size_t CachedFileSystem::Write(size_t file, const void* buffer, size_t size, size_t position) {
        return cache.Write(file, buffer, size, position);
    }
    size_t CachedFileSystem::GetSize(size_t file) {
        return cache.GetSize(file);
    }
    Array<FileInfo> CachedFileSystem::ReadDirectory(const Sequence<char>& path) {
        const Array<FileInfo> tmp = target.ReadDirectory(path);
        Array<FileInfo> ret = cache.ReadDirectory(path);
        for (const FileInfo& info : tmp)
            if (!ret.AddUnique(info)) return Array<FileInfo>();
        return ret;
    }
    bool CachedFileSystem::CreateDirectory(const Sequence<char>& path, bool overwrite) {
        return !overwrite && cache.CreateDirectory(path, false);
    }
    bool CachedFileSystem::Commit(void) {
        const Array<FileInfo> files = cache.GetContentsOfDirectory(""_M);
        for (const FileInfo& file : files) switch (file.type) {
            case FileInfo::Type::File: {
                File src = cache.Open(file.path, OpenMode::Read);
                File dst = target.Open(file.path, OpenMode::Write);
                if (!src.CopyTo(dst)) return false;
                break;
            }
            case FileInfo::Type::Directory: {
                if (!target.CreateDirectory(file.path, false)) return false;
                break;
            }
            default: return false;
        }
        return true;
    }
    bool CachedFileSystem::Revert(void) {
        return cache.CreateDirectory(""_M, true);
    }
}