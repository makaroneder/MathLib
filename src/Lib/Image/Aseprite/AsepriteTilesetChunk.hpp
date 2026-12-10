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

#ifndef MathLib_Image_Aseprite_TilesetChunk_H
#define MathLib_Image_Aseprite_TilesetChunk_H
#include "AsepriteChunkHeader.hpp"
#include "AsepriteString.hpp"

namespace MathLib {
    struct AsepriteTilesetChunk : AsepriteChunkHeader {
        enum class Flag : uint8_t {
            LinkToExternalFile = 0,
            TilesInsideThisFile,
            ID0IsEmpty,
            AutomaticXFlipMatch,
            AutomaticYFlipMatch,
            AutomaticDiagonalFlipMatch,
        };
        uint32_t id;
        uint32_t flags;
        uint32_t tileCount;
        uint32_t width;
        uint32_t height;
        int16_t base;
        uint16_t reserved[7];
        AsepriteString name;
    } __attribute__((packed));
}

#endif