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

#include "File.hpp"
#include "../Host.hpp"
#include "FileSystem.hpp"

namespace MathLib {
    File::File(FileSystem& fileSystem, size_t index) : fileSystem(fileSystem), index(index) {}
    File::~File(void) {
        if (index != SIZE_MAX && !fileSystem.Close(index)) Panic("Failed to close file");
    }
    bool File::Exists(void) const {
        return index != SIZE_MAX;
    }
    size_t File::ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) {
        return index == SIZE_MAX ? 0 : fileSystem.Read(index, buffer, size, position);
    }
    size_t File::WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) {
        return index == SIZE_MAX ? 0 : fileSystem.Write(index, buffer, size, position);
    }
    size_t File::GetSize(void) const {
        return index == SIZE_MAX ? 0 : fileSystem.GetSize(index);
    }
}