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

#ifndef MathLib_MBR_PartitionEntryCHS_H
#define MathLib_MBR_PartitionEntryCHS_H
#include <stdint.h>

namespace MathLib {
    struct MBRPartitionEntryCHS {
        uint8_t head;
        uint8_t sector : 6;
        uint16_t cylinder : 10;

        MBRPartitionEntryCHS(uint32_t lba, uint8_t heads = 16, uint8_t sectors = 63);
        [[nodiscard]] bool operator==(const MBRPartitionEntryCHS& other) const;
        [[nodiscard]] bool operator!=(const MBRPartitionEntryCHS& other) const;
    } __attribute__((packed));
}

#endif