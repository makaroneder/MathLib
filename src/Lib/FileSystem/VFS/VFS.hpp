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

#ifndef MathLib_FileSystem_VFS_H
#define MathLib_FileSystem_VFS_H
#include "VFSFile.hpp"
#include "VFSEntry.hpp"
#include "../../Pair.hpp"

namespace MathLib {
    struct VFS : FileSystem {
        VFS(void);
        [[nodiscard]] bool AddFileSystem(const VFSEntry& entry);
        [[nodiscard]] virtual bool IsValid(void) const override;
        [[nodiscard]] virtual size_t OpenInternal(const Sequence<char>& path, OpenMode mode) override;
        [[nodiscard]] virtual bool Close(size_t file) override;
        [[nodiscard]] virtual size_t Read(size_t file, void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t Write(size_t file, const void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t GetSize(size_t file) override;
        [[nodiscard]] virtual Array<FileInfo> ReadDirectory(const Sequence<char>& path) override;
        [[nodiscard]] virtual bool CreateDirectory(const Sequence<char>& path, bool overwrite) override;

        private:
        [[nodiscard]] bool IsValid(size_t file) const;
        [[nodiscard]] Pair<String, size_t> GetMountpoint(const Sequence<char>& path) const;

        Array<VFSEntry> entries;
        Array<VFSFile> files;
    };
}

#endif