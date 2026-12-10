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

#include "FileSystemUnion.hpp"

namespace MathLib {
    FileSystemUnion::FileSystemUnion(FileSystem& a, FileSystem& b) : a(a), b(b) {}
    bool FileSystemUnion::IsValid(void) const {
        return a.IsValid() && b.IsValid();
    }
    size_t FileSystemUnion::OpenInternal(const Sequence<char>& path, OpenMode mode) {
        size_t ret = a.OpenInternal(path, mode);
        if (ret != SIZE_MAX) return ret * 2;
        ret = b.OpenInternal(path, mode);
        return ret == SIZE_MAX ? SIZE_MAX : ret * 2 + 1;
    }
    bool FileSystemUnion::Close(size_t file) {
        return file != SIZE_MAX && (file % 2 ? b.Close(file / 2) : a.Close(file / 2));
    }
    size_t FileSystemUnion::Read(size_t file, void* buffer, size_t size, size_t position) {
        if (file == SIZE_MAX) return 0;
        return file % 2 ? b.Read(file / 2, buffer, size, position) : a.Read(file / 2, buffer, size, position);
    }
    size_t FileSystemUnion::Write(size_t file, const void* buffer, size_t size, size_t position) {
        if (file == SIZE_MAX) return 0;
        return file % 2 ? b.Write(file / 2, buffer, size, position) : a.Write(file / 2, buffer, size, position);
    }
    size_t FileSystemUnion::GetSize(size_t file) {
        if (file == SIZE_MAX) return 0;
        return file % 2 ? b.GetSize(file / 2) : a.GetSize(file / 2);
    }
    Array<FileInfo> FileSystemUnion::ReadDirectory(const Sequence<char>& path) {
        Array<FileInfo> ret = a.ReadDirectory(path);
        return ret.AddSequenceUnique(b.ReadDirectory(path)) ? ret : Array<FileInfo>();
    }
    bool FileSystemUnion::CreateDirectory(const Sequence<char>& path, bool overwrite) {
        if (overwrite) return a.CreateDirectory(path, true) && b.CreateDirectory(path, true);
        return a.CreateDirectory(path, false) || b.CreateDirectory(path, false);
    }
}