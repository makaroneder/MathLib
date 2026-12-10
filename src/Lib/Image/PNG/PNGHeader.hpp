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

#ifndef MathLib_Image_PNG_Header_H
#define MathLib_Image_PNG_Header_H

namespace MathLib {
    struct PNGHeader {
        static constexpr const char* expectedSignature = "\x89PNG\r\n\x1a\n";
        char signature[8];

        PNGHeader(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif