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

#ifndef MathLib_ACPI_Table_H
#define MathLib_ACPI_Table_H
#include <stdint.h>

namespace MathLib {
    struct ACPITable {
        char signature[4];
        uint32_t length;
        uint8_t revision;
        uint8_t checksum;
        char oemID[6];
        char oemTableID[8];
        uint32_t oemRevision;
        uint32_t creatorID;
        uint32_t creatorRevision;

        [[nodiscard]] bool CheckSignature(const char* expectedSignature) const;
        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] uint32_t GetSize(void) const;
    } __attribute__((packed));
}

#endif