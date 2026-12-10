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

#ifndef MathLib_FileSystem_MemoryEntry_H
#define MathLib_FileSystem_MemoryEntry_H
#include "../../Interfaces/Sequence/ByteArray.hpp"
#include "../FileInfo.hpp"

namespace MathLib {
    struct MemoryFileSystemEntry;
    struct MemoryFileSystemEntry : ByteDevice, Comparable<MemoryFileSystemEntry> {
        enum class Type : uint8_t {
            None,
            File,
            Directory,
        };
        String name;
        ByteArray data;
        Array<MemoryFileSystemEntry> children;
        Type type;

        MemoryFileSystemEntry(void);
        MemoryFileSystemEntry(const String& name, Type type);
        MemoryFileSystemEntry(const String& name, const Array<uint8_t>& data);
        MemoryFileSystemEntry(const String& name, const Array<MemoryFileSystemEntry>& children);
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual size_t ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) override;
        [[nodiscard]] FileInfo ToFileInfo(void) const;
        [[nodiscard]] MemoryFileSystemEntry* Find(const Sequence<char>& path);
        [[nodiscard]] MemoryFileSystemEntry* Create(const Sequence<char>& path, Type retType, bool overwrite);
        [[nodiscard]] Array<FileInfo> ReadDirectory(const Sequence<char>& path);
        [[nodiscard]] virtual bool Equals(const MemoryFileSystemEntry& other) const override;
    };
}

#endif