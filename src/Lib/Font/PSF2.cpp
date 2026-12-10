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

#include "PSF2.hpp"
#include "PSF2Header.hpp"

namespace MathLib {
    size_t PSF2::GetWidth(void) const {
        return width;
    }
    size_t PSF2::GetHeight(void) const {
        return height;
    }
    const uint8_t* PSF2::GetGlyph(size_t glyph) const {
        const size_t i = glyph * bytesPerGlyph;
        return i < glyphs.GetSize() ? glyphs.GetValue() + i : nullptr;
    }
    bool PSF2::Save(Writable& file) const {
        const PSF2Header header = PSF2Header(width, height, glyphs.GetSize(), bytesPerGlyph);
        return file.Write<PSF2Header>(header) && file.WriteBuffer(glyphs.GetValue(), glyphs.GetSize());
    }
    bool PSF2::Load(Readable& file) {
        PSF2Header header;
        if (!file.Read<PSF2Header>(header) || !header.IsValid()) return false;
        width = header.width;
        height = header.height;
        bytesPerGlyph = header.bytesPerGlyph;
        const uint32_t size = header.glyphCount * header.bytesPerGlyph;
        glyphs = size;
        return file.ReadBuffer(glyphs.GetValue(), size);
    }
}