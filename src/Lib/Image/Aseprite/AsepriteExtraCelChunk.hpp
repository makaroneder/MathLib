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

#ifndef MathLib_Image_Aseprite_ExtraCelChunk_H
#define MathLib_Image_Aseprite_ExtraCelChunk_H
#include "AsepriteChunkHeader.hpp"

namespace MathLib {
    struct AsepriteExtraCelChunk : AsepriteChunkHeader {
        enum class Flag : uint8_t {
            PreciseBounds = 0,
        };
        uint32_t flags;
        uint32_t x;
        uint32_t y;
        uint32_t width;
        uint32_t height;
        uint64_t reserved2[2];
    } __attribute__((packed));
}

#endif