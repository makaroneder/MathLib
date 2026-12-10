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
#ifndef GDTEntry_H
#define GDTEntry_H
#include <stdint.h>

struct GDTEntry {
    uint16_t limit1;
    uint32_t base1 : 24;
    bool accessed : 1;
    bool readWrite : 1;
    bool directionOrConformingBit : 1;
    bool executable : 1;
    bool type : 1;
    uint8_t ring : 2;
    bool present : 1;
    uint8_t limit2 : 4;
    uint8_t reserved : 1;
    bool longModeCode : 1;
    bool segment32 : 1;
    bool pageGranularity : 1;
    uint8_t base2;

    uint32_t GetBase(void) const;
    void SetBase(uint32_t base);
    [[nodiscard]] bool SetLimit(uint32_t limit);
} __attribute__((packed));

#endif
#endif