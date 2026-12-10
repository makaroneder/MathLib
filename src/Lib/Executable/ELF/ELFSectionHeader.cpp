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

#include "ELFSectionHeader.hpp"

namespace MathLib {
    bool ELFSectionHeader::operator==(const ELFSectionHeader& other) const {
        return name == other.name && type == other.type && writable == other.writable && inMemory == other.inMemory && executable == other.executable && reserved1 == other.reserved1 && mergable == other.mergable && containsStrings == other.containsStrings && hasSHTIndex == other.hasSHTIndex && preserveLinkOrder == other.preserveLinkOrder && osSpecificHandling == other.osSpecificHandling && isInGroup == other.isInGroup && hasThreadLocalData == other.hasThreadLocalData && compressed == other.compressed && reserved2 == other.reserved2 && retain == other.retain && reserved3 == other.reserved3 && specialOrdering == other.specialOrdering && exclude == other.exclude && reserved4 == other.reserved4 && address == other.address && offset == other.offset && size == other.size && link == other.link && info == other.info && alignment == other.alignment && entrySize == other.entrySize;
    }
    bool ELFSectionHeader::operator!=(const ELFSectionHeader& other) const {
        return !(*this == other);
    }
}