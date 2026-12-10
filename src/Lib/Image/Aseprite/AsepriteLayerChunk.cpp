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

#include "AsepriteLayerChunk.hpp"

namespace MathLib {
    AsepriteLayerChunk::AsepriteLayerChunk(uint16_t width, uint16_t height) : AsepriteChunkHeader(sizeof(AsepriteLayerChunk) - sizeof(AsepriteChunkHeader), AsepriteChunkHeader::Type::Layer), flags((1 << (uint8_t)Flag::Visible) | (1 << (uint8_t)Flag::Editable)), type(Type::Normal), childLevel(0), defaultWidth(width), defaultHeight(height), blendMode(BlendMode::Normal), opacity(UINT8_MAX), name() {}
}