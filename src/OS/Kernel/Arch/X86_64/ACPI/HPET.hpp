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
#ifndef HPET_H
#define HPET_H
#include "GenericAddressStructure.hpp"
#include <ACPI/ACPITable.hpp>

struct HPET : MathLib::ACPITable {
    static constexpr const char* expectedSignature = "HPET";
    uint8_t hardwareRevision;
    uint8_t comparatorCount : 5;
    uint8_t counterSize : 1;
    uint8_t reserved : 1;
    bool legacyIRQReplacement : 1;
    uint16_t pciVendor;
    GenericAddressStructure address;
    uint8_t number;
    uint16_t minimumTick;
    uint8_t pageProtection;
} __attribute__((packed));

#endif
#endif