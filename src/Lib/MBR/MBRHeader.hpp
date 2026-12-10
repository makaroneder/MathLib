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

#ifndef MathLib_MBR_Header_H
#define MathLib_MBR_Header_H
#include "MBRPartitionEntry.hpp"

namespace MathLib {
    struct MBRHeader {
        static constexpr uint16_t expectedSignature = 0xaa55;
        enum class Attributes : uint16_t {
            Normal = 0,
            ReadOnly = 0x5a5a,
        };
        uint8_t code[440];
        uint32_t uniqueDiskID;
        Attributes attributes;
        MBRPartitionEntry entries[4];
        uint16_t signature;

        MBRHeader(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif