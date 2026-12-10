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

#ifndef MathLib_FileSystem_H
#define MathLib_FileSystem_H
#include "../Database.hpp"
#include "SeekMode.hpp"
#include "OpenMode.hpp"
#include "FileInfo.hpp"
#include "File.hpp"

namespace MathLib {
    struct FileSystem : Database {
        [[nodiscard]] File Open(const Sequence<char>& path, OpenMode mode);
        [[nodiscard]] virtual bool IsValid(void) const = 0;
        [[nodiscard]] virtual size_t OpenInternal(const Sequence<char>& path, OpenMode mode) = 0;
        [[nodiscard]] virtual bool Close(size_t file) = 0;
        [[nodiscard]] virtual size_t Read(size_t file, void* buffer, size_t size, size_t position) = 0;
        [[nodiscard]] virtual size_t Write(size_t file, const void* buffer, size_t size, size_t position) = 0;
        [[nodiscard]] virtual size_t GetSize(size_t file) = 0;
        [[nodiscard]] virtual Array<FileInfo> ReadDirectory(const Sequence<char>& path) = 0;
        [[nodiscard]] virtual bool CreateDirectory(const Sequence<char>& path, bool overwrite) = 0;
        [[nodiscard]] String ListFiles(const Sequence<char>& path, size_t maxDepth, const Sequence<char>& padding = ""_M);
        [[nodiscard]] bool ListFiles(Writable& logger, const Sequence<char>& path, size_t maxDepth, const Sequence<char>& padding = ""_M);
        [[nodiscard]] bool ListFiles(Writable* logger, const Sequence<char>& path, size_t maxDepth, const Sequence<char>& padding = ""_M);
        [[nodiscard]] Array<FileInfo> GetContentsOfDirectory(const Sequence<char>& path);
        [[nodiscard]] virtual bool CreateRecord(const Sequence<char>& path, const Sequence<uint8_t>& data) override;
        [[nodiscard]] virtual Array<uint8_t> Read(const Sequence<char>& path) override;
        [[nodiscard]] virtual bool Overwrite(const Sequence<char>& path, const void* buffer, size_t size, size_t position) override;
    };
}

#endif