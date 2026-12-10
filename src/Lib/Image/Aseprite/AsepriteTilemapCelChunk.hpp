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

#ifndef MathLib_Image_Aseprite_TilemapCelChunk_H
#define MathLib_Image_Aseprite_TilemapCelChunk_H
#include "AsepriteCelChunk.hpp"

namespace MathLib {
    struct AsepriteTilemapCelChunk : AsepriteCelChunk {
        uint16_t width;
        uint16_t height;
        uint16_t bitsPerTile;
        uint32_t idBitmask;
        uint32_t xFlipBitmask;
        uint32_t yFlipBitmask;
        uint32_t diagonalFlipBitmask;
        uint16_t reserved[5];
        uint8_t tiles[];
    } __attribute__((packed));
}

#endif