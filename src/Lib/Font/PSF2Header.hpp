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

#ifndef MathLib_Font_PSF2Header_H
#define MathLib_Font_PSF2Header_H
#include <stdint.h>

namespace MathLib {
    struct PSF2Header {
        static constexpr uint32_t expectedSignature = 0x864ab572;
        static constexpr uint32_t expectedVersion = 0;
        uint32_t signature;
        uint32_t version;
        uint32_t headerSize;
        bool hasUnicodeTable : 1;
        uint32_t reserved : 31;
        uint32_t glyphCount;
        uint32_t bytesPerGlyph;
        uint32_t height;
        uint32_t width;

        PSF2Header(void);
        PSF2Header(uint32_t width, uint32_t height, uint32_t glyphCount, uint32_t bytesPerGlyph);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif