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

#ifndef MathLib_FileSystem_ExtendedFileSystem_H
#define MathLib_FileSystem_ExtendedFileSystem_H
#include "../PhysicalFileSystem.hpp"
#include "ExtendedFileSystemInode.hpp"
#include "ExtendedFileSystemSuperblock.hpp"

namespace MathLib {
    struct ExtendedFileSystem : PhysicalFileSystem {
        ExtendedFileSystem(ByteDevice& disk);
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
        ExtendedFileSystemSuperblock superblock;
        Array<size_t> files;
        uint32_t blockGroupCount;

        [[nodiscard]] size_t GetInode(const Sequence<char>& path);
        [[nodiscard]] ExtendedFileSystemInode GetInodeStruct(size_t inode);
        [[nodiscard]] size_t ReadInode(const ExtendedFileSystemInode& inode, void* buffer, size_t size, size_t position);
        [[nodiscard]] uint32_t GetBlockFromInode(const ExtendedFileSystemInode& inode, size_t block);
        [[nodiscard]] size_t BlockToLBA(size_t block) const;
        [[nodiscard]] size_t GetInodeBlockGroup(size_t inode) const;
        [[nodiscard]] size_t GetInodeIndex(size_t inode) const;
    };
}

#endif