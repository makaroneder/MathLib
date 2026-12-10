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

#ifndef MathLib_Image_PNG_IHDRChunk_H
#define MathLib_Image_PNG_IHDRChunk_H
#include "PNGChunk.hpp"

namespace MathLib {
    struct IHDRChunk : PNGChunk {
        static constexpr const char* expectedType = "IHDR";
        enum class ColorType : uint8_t {
            Grayscale = 0,
            RGB = 2,
            Indexed,
            GrayscaleAlpha,
            RGBA = 6,
        };
        enum class CompressionMethod : uint8_t {
            Deflate = 0,
        };
        enum class FilterMethod : uint8_t {
            None = 0,
        };
        enum class InterlaceMethod : uint8_t {
            None = 0,
            Adam7,
        };
        uint32_t width;
        uint32_t height;
        uint8_t bitDepth;
        ColorType colorType;
        CompressionMethod compressionMethod;
        FilterMethod filterMethod;
        InterlaceMethod interlaceMethod;

        IHDRChunk(uint32_t width, uint32_t height, uint8_t bitDepth, ColorType colorType, CompressionMethod compressionMethod, FilterMethod filterMethod, InterlaceMethod interlaceMethod);
    } __attribute__((packed));
}

#endif