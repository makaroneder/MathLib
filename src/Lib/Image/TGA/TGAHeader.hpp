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

#ifndef MathLib_Image_TGA_Header_H
#define MathLib_Image_TGA_Header_H
#include <stdint.h>

namespace MathLib {
    struct TGAHeader {
        enum class ImageType : uint8_t {
            None = 0,
            UncompressedColorMapped,
            UncompressedTrueColor,
            UncompressedGrayscale,
            RunLengthEncodedColorMapped,
            RunLengthEncodedTrueColor,
            RunLengthEncodedGrayscale,
        };
        uint8_t idLength;
        uint8_t colorMapType;
        ImageType imageType;
        uint16_t colorMapFirstEntryIndex;
        uint16_t colorMapLength;
        uint8_t colorMapEntrySize;
        uint16_t xOrigin;
        uint16_t yOrigin;
        uint16_t width;
        uint16_t height;
        uint8_t pixelDepth;
        uint8_t alphaDepth : 4;
        bool rightLeft : 1;
        bool topBottom : 1;
        uint8_t reserved : 2;

        TGAHeader(void);
        TGAHeader(uint8_t idLength, ImageType imageType, uint16_t width, uint16_t height, uint8_t pixelDepth);
    } __attribute__((packed));
}

#endif