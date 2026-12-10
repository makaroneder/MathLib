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

#include "PSF2Header.hpp"

namespace MathLib {
    PSF2Header::PSF2Header(void) : signature(0), version(0), headerSize(0), hasUnicodeTable(false), reserved(0), glyphCount(0), bytesPerGlyph(0), height(0), width(0) {}
    PSF2Header::PSF2Header(uint32_t width, uint32_t height, uint32_t glyphCount, uint32_t bytesPerGlyph) : signature(expectedSignature), version(expectedVersion), headerSize(sizeof(PSF2Header)), hasUnicodeTable(false), reserved(0), glyphCount(glyphCount), bytesPerGlyph(bytesPerGlyph), height(height), width(width) {}
    bool PSF2Header::IsValid(void) const {
        return signature == expectedSignature && version == expectedVersion && headerSize >= sizeof(PSF2Header);
    }
}