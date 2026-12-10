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

#include "PSF1Header.hpp"

namespace MathLib {
    PSF1Header::PSF1Header(void) : signature(0), has512Glyphs(false), hasUnicodeTable(false), reserved(0), charSize(0) {}
    PSF1Header::PSF1Header(uint8_t height, bool has512Glyphs) : signature(expectedSignature), has512Glyphs(has512Glyphs), hasUnicodeTable(false), reserved(0), charSize(height) {}
    bool PSF1Header::IsValid(void) const {
        return signature == expectedSignature;
    }
    uint16_t PSF1Header::GetGlyphCount(void) const {
        return 256 + has512Glyphs * 256;
    }
}