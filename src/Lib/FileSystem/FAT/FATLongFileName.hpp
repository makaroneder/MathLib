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

#ifndef MathLib_FileSystem_FAT_LongFileName_H
#define MathLib_FileSystem_FAT_LongFileName_H
#include <stdint.h>

namespace MathLib {
    struct FATLongFileName {
        static constexpr uint8_t expectedSignature = 0x0f;
        uint8_t order;
        char16_t name1[5];
        uint8_t signature;
        uint8_t type;
        uint8_t checksum;
        char16_t name2[6];
        uint16_t reserved;
        char16_t name3[2];

        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif