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

#ifndef MathLib_Image_Aseprite_ColorProfileChunk_H
#define MathLib_Image_Aseprite_ColorProfileChunk_H
#include "AsepriteChunkHeader.hpp"

namespace MathLib {
    struct AsepriteColorProfileChunk : AsepriteChunkHeader {
        enum class Flag : uint8_t {
            UseSpecialGamma = 0,
        };
        enum class Type : uint16_t {
            NoColorProfile = 0,
            SRGB,
            ICC,
        } type;
        uint32_t flags;
        uint32_t gamma;
        uint64_t reserved2;
    } __attribute__((packed));
}

#endif