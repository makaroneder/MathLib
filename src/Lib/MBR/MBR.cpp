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

#include "MBR.hpp"

namespace MathLib {
    MBR::MBR(ByteDevice& base) : PartitionManager(base) {
        MBRHeader header;
        // TODO: Parse extended partitions
        if (ReadPositioned<MBRHeader>(header, 0) && header.IsValid()) {
            for (uint8_t i = 0; i < 4; i++) {
                if (header.entries[i].id != MBRPartitionEntry::ID::Empty && !partitions.Add(header.entries[i])) Panic("Failed to add partition range");
            }
        }
    }
    size_t MBR::GetSectorSize(void) const {
        return 512;
    }
    Array<MBRPartitionEntry> MBR::GetPartitionEntries(void) const {
        return partitions;
    }
    Array<Interval<size_t>> MBR::GetPartitionRanges(void) const {
        Array<Interval<size_t>> ret = Array<Interval<size_t>>(partitions.GetSize());
        for (size_t i = 0; i < ret.GetSize(); i++) ret.At(i) = partitions.At(i).GetInterval();
        return ret;
    }
}