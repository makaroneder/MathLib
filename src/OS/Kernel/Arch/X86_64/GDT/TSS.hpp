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
#ifndef TSS_H
#define TSS_H
#include <stdint.h>

struct TSS {
    uint32_t reserved1;
    uint64_t sp[3];
    uint64_t reserved2;
    uint64_t interruptStackTable[7];
    uint64_t reserved3;
    uint16_t reserved4;
    uint16_t ioMap;
} __attribute__((packed));

void InitTSS(void);

#endif
#endif