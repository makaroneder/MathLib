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

#include "AsepriteImageCelChunk.hpp"

namespace MathLib {
    AsepriteImageCelChunk::AsepriteImageCelChunk(uint16_t width, uint16_t height, bool raw) : AsepriteCelChunk(2 * sizeof(uint16_t) + width * height * sizeof(uint32_t), raw ? AsepriteCelChunk::Type::Raw : AsepriteCelChunk::Type::CompressedImage), width(width), height(height) {}
}
