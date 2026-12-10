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

#ifndef MathLib_Image_Aseprite_CelChunk_H
#define MathLib_Image_Aseprite_CelChunk_H
#include "AsepriteChunkHeader.hpp"

namespace MathLib {
    struct AsepriteCelChunk : AsepriteChunkHeader {
        enum class Type : uint16_t {
            Raw = 0,
            Linked,
            CompressedImage,
            CompressedTilemap,
        };
        uint16_t layer;
        int16_t x;
        int16_t y;
        uint8_t opacity;
        Type type;
        uint16_t z;
        uint8_t reserved[5];

        AsepriteCelChunk(uint32_t size, Type type);
    } __attribute__((packed));
}

#endif