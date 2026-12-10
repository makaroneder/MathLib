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

#include "PSF1.hpp"
#include "PSF1Header.hpp"

namespace MathLib {
    size_t PSF1::GetWidth(void) const {
        return width;
    }
    size_t PSF1::GetHeight(void) const {
        return height;
    }
    const uint8_t* PSF1::GetGlyph(size_t glyph) const {
        const size_t i = glyph * height;
        return i < glyphs.GetSize() ? glyphs.GetValue() + i : nullptr;
    }
    bool PSF1::Save(Writable& file) const {
        const PSF1Header header = PSF1Header(height, glyphs.GetSize() == 512);
        return file.Write<PSF1Header>(header) && file.WriteBuffer(glyphs.GetValue(), glyphs.GetSize());
    }
    bool PSF1::Load(Readable& file) {
        PSF1Header header;
        if (!file.Read<PSF1Header>(header) || !header.IsValid()) return false;
        height = header.charSize;
        const uint32_t size = header.GetGlyphCount() * header.charSize;
        glyphs = size;
        return file.ReadBuffer(glyphs.GetValue(), size);
    }
}