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

#ifndef MathLib_Interfaces_Saveable_H
#define MathLib_Interfaces_Saveable_H
#include "ByteDevice.hpp"
#include "../FileSystem/FileSystem.hpp"

namespace MathLib {
    struct Saveable : Allocatable {
        [[nodiscard]] virtual bool Save(Writable& file) const = 0;
        [[nodiscard]] virtual bool Load(Readable& file) = 0;
        [[nodiscard]] bool SaveFromPath(FileSystem& fileSystem, const Sequence<char>& path) const;
        [[nodiscard]] bool SaveFromPath(FileSystem* fileSystem, const Sequence<char>& path) const;
        [[nodiscard]] bool SaveFromDatabase(Database& database, const Sequence<char>& path) const;
        [[nodiscard]] bool SaveFromDatabase(Database* database, const Sequence<char>& path) const;
        [[nodiscard]] bool LoadFromPath(FileSystem& fileSystem, const Sequence<char>& path);
        [[nodiscard]] bool LoadFromPath(FileSystem* fileSystem, const Sequence<char>& path);
        [[nodiscard]] bool LoadFromDatabase(Database& database, const Sequence<char>& path);
        [[nodiscard]] bool LoadFromDatabase(Database* database, const Sequence<char>& path);
        [[nodiscard]] bool LoadFromSequence(const Sequence<uint8_t>& sequence);
    };
}

#endif