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

#ifndef MathLib_Font_PSF1Header_H
#define MathLib_Font_PSF1Header_H
#include <stdint.h>

namespace MathLib {
    struct PSF1Header {
        static constexpr uint16_t expectedSignature = 0x0436;
        uint16_t signature;
        bool has512Glyphs : 1;
        bool hasUnicodeTable : 2;
        uint8_t reserved : 5;
        uint8_t charSize;

        PSF1Header(void);
        PSF1Header(uint8_t height, bool has512Glyphs);
        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] uint16_t GetGlyphCount(void) const;
    } __attribute__((packed));
}

#endif