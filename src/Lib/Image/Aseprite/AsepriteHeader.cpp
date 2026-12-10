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

#include "AsepriteHeader.hpp"

namespace MathLib {
    AsepriteHeader::AsepriteHeader(void) : size(0), signature(expectedSignature), frames(0), width(0), height(0), bpp(0), flags(0), speed(0), reserved2(0), paletteEntry(0), colors(0), pixelWidth(0), pixelHeight(0), gridX(0), gridY(0), gridWidth(0), gridHeight(0) {}
    bool AsepriteHeader::IsValid(void) const {
        return signature == expectedSignature;
    }
}