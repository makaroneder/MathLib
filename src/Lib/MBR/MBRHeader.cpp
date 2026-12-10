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

#include "MBRHeader.hpp"
#include "../Memory.hpp"

namespace MathLib {
    MBRHeader::MBRHeader(void) : uniqueDiskID(0xbeefed00), attributes(Attributes::Normal), signature(expectedSignature) {
        for (uint8_t i = 0; i < 4; i++) entries[i] = MBRPartitionEntry();
    }
    bool MBRHeader::IsValid(void) const {
        bool active = false;
        for (uint8_t i = 0; i < 4; i++) {
            if (!entries[i].IsValid()) return false;
            else if (entries[i].type == MBRPartitionEntry::Type::Active) {
                if (active) return false;
                active = true;
            }
        }
        return (attributes == Attributes::Normal || attributes == Attributes::ReadOnly) && signature == expectedSignature;
    }
}