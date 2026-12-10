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
#ifndef MCFG_H
#define MCFG_H
#include <ACPI/ACPITable.hpp>

struct MCFGEntry {
    uint64_t address;
    uint16_t pciSegment;
    uint8_t startBus;
    uint8_t endBus;
    uint32_t reserved;
} __attribute__((packed));
struct MCFG : MathLib::ACPITable {
    static constexpr const char* expectedSignature = "MCFG";
    uint64_t reserved;
    MCFGEntry entries[];
} __attribute__((packed));

#endif
#endif