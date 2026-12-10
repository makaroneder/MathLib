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

#ifndef MathLib_Image_Aseprite_ChunkHeader_H
#define MathLib_Image_Aseprite_ChunkHeader_H
#include <stdint.h>

namespace MathLib {
    struct AsepriteChunkHeader {
        enum class Type : uint16_t {
            OldPalette6 = 0x0004,
            OldPalette8 = 0x0011,
            Layer = 0x2004,
            Cel,
            CelExtra,
            ColorProfile,
            ExternalFiles,
            Mask = 0x2016,
            Path,
            Tags,
            Palette,
            UserData,
            Slice = 0x2022,
            Tileset,
        };
        uint32_t size;
        Type type;

        AsepriteChunkHeader(uint32_t size, Type type);
    } __attribute__((packed));
}

#endif