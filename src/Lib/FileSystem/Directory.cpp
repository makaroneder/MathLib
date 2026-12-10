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

#include "Directory.hpp"

namespace MathLib {
    Directory::Directory(FileSystem& base, const Sequence<char>& basePath) : basePath(CollectionToString(basePath)), base(base) {}
    bool Directory::IsValid(void) const {
        return base.IsValid();
    }
    size_t Directory::OpenInternal(const Sequence<char>& path, OpenMode mode) {
        return base.OpenInternal(basePath + '/' + path, mode);
    }
    bool Directory::Close(size_t file) {
        return file != SIZE_MAX && base.Close(file);
    }
    size_t Directory::Read(size_t file, void* buffer, size_t size, size_t position) {
        return file == SIZE_MAX ? 0 : base.Read(file, buffer, size, position);
    }
    size_t Directory::Write(size_t file, const void* buffer, size_t size, size_t position) {
        return file == SIZE_MAX ? 0 : base.Write(file, buffer, size, position);
    }
    size_t Directory::GetSize(size_t file) {
        return file == SIZE_MAX ? 0 : base.GetSize(file);
    }
    Array<FileInfo> Directory::ReadDirectory(const Sequence<char>& path) {
        return base.ReadDirectory(basePath + '/' + path);
    }
    bool Directory::CreateDirectory(const Sequence<char>& path, bool overwrite) {
        return base.CreateDirectory(basePath + '/' + path, overwrite);
    }
}