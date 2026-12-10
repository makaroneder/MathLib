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

#include "MBRPartitionEntry.hpp"

namespace MathLib {
    MBRPartitionEntry::MBRPartitionEntry(void) : MBRPartitionEntry(Interval<uint32_t>(), ID::Empty) {}
    MBRPartitionEntry::MBRPartitionEntry(const Interval<uint32_t>& lba, ID id, Type type, uint8_t heads, uint8_t sectors) : type(type), startCHS(MBRPartitionEntryCHS(lba.GetMin(), heads, sectors)), id(id), endCHS(MBRPartitionEntryCHS(lba.GetMax(), heads, sectors)), startLBA(lba.GetMin()), sectorCount(lba.GetSize()) {}
    bool MBRPartitionEntry::IsValid(void) const {
        return (type == Type::Normal || type == Type::Active) && !(id == ID::Empty && type == Type::Active);
    }
    Interval<size_t> MBRPartitionEntry::GetInterval(void) const {
        return Interval<size_t>((startLBA + 1) * 512, (startLBA + sectorCount + 1) * 512);
    }
    bool MBRPartitionEntry::operator==(const MBRPartitionEntry& other) const {
        return type == other.type && startCHS == other.startCHS && id == other.id && endCHS == other.endCHS && startLBA == other.startLBA && sectorCount == other.sectorCount;
    }
    bool MBRPartitionEntry::operator!=(const MBRPartitionEntry& other) const {
        return !(*this == other);
    }
}