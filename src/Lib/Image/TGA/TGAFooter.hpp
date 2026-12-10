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

#ifndef MathLib_Image_TGA_Footer_H
#define MathLib_Image_TGA_Footer_H
#include <stdint.h>

namespace MathLib {
    struct TGAFooter {
        static constexpr const char* expectedSignature = "TRUEVISION-XFILE.";
        uint32_t extensionOffset;
        uint32_t developerOffset;
        char signature[18];

        TGAFooter(void);
        TGAFooter(uint32_t extensionOffset, uint32_t developerOffset);
    } __attribute__((packed));
}

#endif