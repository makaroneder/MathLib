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

#include "PNGChunk.hpp"
#include "../../Utils.hpp"

namespace MathLib {
    PNGChunk::PNGChunk(void) {}
    PNGChunk::PNGChunk(uint32_t length, const char* signature) : length(SwapEndian32(length)) {
        for (uint8_t i = 0; i < SizeOfArray(type); i++) type[i] = signature[i];
    }
    bool PNGChunk::IsCritical(void) const {
        return IsUpper(type[0]);
    }
    bool PNGChunk::IsPublic(void) const {
        return IsUpper(type[1]);
    }
    bool PNGChunk::IsValid(void) const {
        return IsUpper(type[2]);
    }
    bool PNGChunk::IsSafeToCopy(void) const {
        return IsLower(type[3]);
    }
}