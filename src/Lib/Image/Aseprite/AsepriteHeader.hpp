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

#ifndef MathLib_Image_Aseprite_Header_H
#define MathLib_Image_Aseprite_Header_H
#include <stdint.h>

namespace MathLib {
    struct AsepriteHeader {
        static constexpr uint16_t expectedSignature = 0xa5e0;
        enum class Flag : uint8_t {
            HasOpacityLayer = 0,
        };

        uint32_t size;
        uint16_t signature;
        uint16_t frames;
        uint16_t width;
        uint16_t height;
        uint16_t bpp;
        uint32_t flags;
        uint16_t speed;
        uint64_t reserved2;
        uint8_t paletteEntry;
        uint8_t reserved3[3];
        uint16_t colors;
        uint8_t pixelWidth;
        uint8_t pixelHeight;
        int16_t gridX;
        int16_t gridY;
        uint16_t gridWidth;
        uint16_t gridHeight;
        uint32_t reserved4[21];

        AsepriteHeader(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif