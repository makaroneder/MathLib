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
#ifndef PCIHeader0_H
#define PCIHeader0_H
#include "PCIHeader.hpp"

struct PCIHeader0 : PCIHeader {
    uint32_t bar[6];
    uint32_t cis;
    uint16_t subSystemVendorID;
    uint16_t subSystemID;
    uint32_t expansionROM;
    uint8_t capabilities;
    uint64_t reserved : 56;
    uint8_t interruptLine;
    uint8_t interruptPin;
    uint8_t minGrant;
    uint8_t maxLatency;
} __attribute__((packed));

#endif
#endif