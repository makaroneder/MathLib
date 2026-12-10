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
#ifndef BGRT_H
#define BGRT_H
#include <ACPI/ACPITable.hpp>

struct BGRT : MathLib::ACPITable {
    static constexpr const char* expectedSignature = "BGRT";
    static constexpr const uint16_t expectedVersion = 1;
    enum class Type : uint8_t {
        Bitmap = 0,
    };

    uint16_t version;
    uint8_t reserved : 5;
    uint8_t orientation : 2;
    bool displayed : 1;
    Type type;
    uint64_t address;
    uint32_t x;
    uint32_t y;

    [[nodiscard]] bool IsValid(void) const;
} __attribute__((packed));

#endif
#endif