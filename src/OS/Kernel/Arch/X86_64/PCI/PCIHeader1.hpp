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
#ifndef PCIHeader1_H
#define PCIHeader1_H
#include "PCIHeader.hpp"

struct PCIHeader1 : PCIHeader {
    uint32_t bar[2];
    uint8_t primaryBus;
    uint8_t secondaryBus;
    uint8_t subordinateBus;
    uint8_t secondaryLatencyTimer;
    uint8_t ioBase;
    uint8_t ioLimit;
    uint16_t secondaryStatus;
    uint16_t memoryBase;
    uint16_t memoryLimit;
    uint16_t prefetchableMemoryBase;
    uint16_t prefetchableMemoryLimit;
    uint32_t prefetchableMemoryBaseUpper32Bits;
    uint32_t prefetchableMemoryLimitUpper32Bits;
    uint16_t ioBaseUpper16Bits;
    uint16_t ioLimitUpper16Bits;
    uint8_t capabilities;
    uint32_t reserved : 24;
    uint32_t expansionROM;
    uint8_t interruptLine;
    uint8_t interruptPin;
    uint16_t bridgeControl;
} __attribute__((packed));

#endif
#endif