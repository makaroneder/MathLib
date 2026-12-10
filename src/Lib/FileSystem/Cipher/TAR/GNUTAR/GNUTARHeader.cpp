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

#include "GNUTARHeader.hpp"

namespace MathLib {
    bool GNUTARHeader::IsValid(void) const {
        return ExtendedTARHeader::IsValid(expectedSignature, expectedVersion);
    }
    bool GNUTARHeader::Create(const Sequence<char>& path_, size_t dataSize) {
        extended = false;
        reserved1 = 0;
        for (uint8_t i = 0; i < SizeOfArray(lastAccessTime); i++)
            lastAccessTime[i] = lastChangeTime[i] = offset[i] = gnuSize[i] = '\0';
        for (uint8_t i = 0; i < SizeOfArray(longNames); i++) longNames[i] = '\0';
        for (uint8_t i = 0; i < SizeOfArray(sparse); i++) {
            for (uint8_t j = 0; j < SizeOfArray(sparse[i].offset); j++) {
                sparse[i].offset[j] = '\0';
                sparse[i].size[j] = '\0';
            }
        }
        for (uint8_t i = 0; i < SizeOfArray(reserved2); i++) reserved2[i] = 0;
        return ExtendedTARHeader::Create(path_, dataSize, expectedSignature, expectedVersion);
    }
}