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

#include "FATFSInfo.hpp"
#include "../../Typedefs.hpp"

namespace MathLib {
    bool FATFSInfo::IsValid(void) const {
        return *(const uint32_t*)&signature1 == *(const uint32_t*)&expectedSignature1 && *(const uint32_t*)&signature2 == *(const uint32_t*)&expectedSignature2 && signature3 == expectedSignature3;
    }
    bool FATFSInfo::operator==(const FATFSInfo& other) const {
        if (*(const uint32_t*)signature1 != *(const uint32_t*)other.signature1 || *(const uint32_t*)signature2 != *(const uint32_t*)other.signature2 || lastFreeCluster != other.lastFreeCluster || firstAvailableCluster != other.firstAvailableCluster || signature3 != other.signature3) return false;
        for (uint8_t i = 0; i < SizeOfArray(reserved1); i++)
            if (reserved1[i] != other.reserved1[i]) return false;
        for (uint8_t i = 0; i < SizeOfArray(reserved2); i++)
            if (reserved2[i] != other.reserved2[i]) return false;
        return true;
    }
    bool FATFSInfo::operator!=(const FATFSInfo& other) const {
        return !(*this == other);
    }
}