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

#ifdef __x86_64__
#ifndef HBACommandHeader_H
#define HBACommandHeader_H
#include <stdint.h>

struct HBACommandHeader {
    uint8_t cmdFisLen : 5;
    bool atapi : 1;
    bool write : 1;
    bool prefetchable : 1;
    bool reset : 1;
    bool bist : 1;
    bool clearBusy : 1;
    uint8_t reserved1 : 1;
    uint8_t portMultiplier : 4;
    uint16_t prdtLen;
    uint32_t prdbCount;
    uint64_t cmdTableBaseAddress;
    uint64_t reserved2[2];
};

#endif
#endif