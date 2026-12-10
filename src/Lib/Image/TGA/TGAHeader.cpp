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

#include "TGAHeader.hpp"

namespace MathLib {
    TGAHeader::TGAHeader(void) : idLength(0), colorMapType(0), imageType(ImageType::None), colorMapFirstEntryIndex(0), colorMapLength(0), colorMapEntrySize(0), xOrigin(0), yOrigin(0), width(0), height(0), pixelDepth(0), alphaDepth(0), rightLeft(false), topBottom(true), reserved(0) {}
    TGAHeader::TGAHeader(uint8_t idLength, ImageType imageType, uint16_t width, uint16_t height, uint8_t pixelDepth) : idLength(idLength), colorMapType(0), imageType(imageType), colorMapFirstEntryIndex(0), colorMapLength(0), colorMapEntrySize(0), xOrigin(0), yOrigin(height), width(width), height(height), pixelDepth(pixelDepth), alphaDepth(0), rightLeft(false), topBottom(true), reserved(0) {}
}