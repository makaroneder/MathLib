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
#ifndef FACS_H
#define FACS_H
#include <stdint.h>

struct FACS {
    static constexpr const char* expectedSignature = "FACS";
    char signature[4];
    uint32_t length;
    uint32_t hardwareSignature;
    uint32_t firmwareWakingVector;
    uint32_t globalLock;
    bool s4BIOS : 1;
    bool wakingVector64Support : 1;
    uint32_t reserved1 : 30;
    uint64_t firmwareWakingVector2;
    uint8_t version;
    uint32_t reserved2 : 24;
    bool wakingVector64Requirement : 1;
    uint32_t reserved3 : 31;
    uint64_t reserved4[3];
} __attribute__((packed));

#endif
#endif