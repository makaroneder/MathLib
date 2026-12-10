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

#include "IHDRChunk.hpp"
#include "../../Utils.hpp"

namespace MathLib {
    IHDRChunk::IHDRChunk(uint32_t width, uint32_t height, uint8_t bitDepth, ColorType colorType, CompressionMethod compressionMethod, FilterMethod filterMethod, InterlaceMethod interlaceMethod) : PNGChunk(sizeof(IHDRChunk) - sizeof(PNGChunk), expectedType), width(SwapEndian32(width)), height(SwapEndian32(height)), bitDepth(bitDepth), colorType(colorType), compressionMethod(compressionMethod), filterMethod(filterMethod), interlaceMethod(interlaceMethod) {}
}