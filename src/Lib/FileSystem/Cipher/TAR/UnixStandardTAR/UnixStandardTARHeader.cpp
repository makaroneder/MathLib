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

#include "UnixStandardTARHeader.hpp"

namespace MathLib {
    bool UnixStandardTARHeader::IsValid(void) const {
        return ExtendedTARHeader::IsValid(expectedSignature, expectedVersion);
    }
    String UnixStandardTARHeader::GetName(void) const {
        const String name = TARHeader::GetName();
        return pathPrefix[0] ? String(pathPrefix) + '/' + name : name;
    }
    bool UnixStandardTARHeader::Create(const Sequence<char>& path_, size_t dataSize) {
        for (uint8_t i = 0; i < SizeOfArray(pathPrefix); i++) pathPrefix[i] = '\0';
        for (uint8_t i = 0; i < SizeOfArray(reserved); i++) reserved[i] = 0;
        return ExtendedTARHeader::Create(path_, dataSize, expectedSignature, expectedVersion);
    }
}