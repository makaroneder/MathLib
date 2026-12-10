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

#include "ExtendedTARHeader.hpp"

namespace MathLib {
    bool ExtendedTARHeader::IsValid(const char* expectedSignature, const char* expectedVersion) const {
        if (!TARHeader::IsValid()) return false;
        for (uint8_t i = 0; i < SizeOfArray(signature); i++)
            if (signature[i] != expectedSignature[i]) return false;
        for (uint8_t i = 0; i < SizeOfArray(version); i++)
            if (version[i] != expectedVersion[i]) return false;
        return true;
    }
    bool ExtendedTARHeader::Create(const Sequence<char>& path_, size_t dataSize, const char* expectedSignature, const char* expectedVersion) {
        for (uint8_t i = 0; i < SizeOfArray(signature); i++) signature[i] = expectedSignature[i];
        for (uint8_t i = 0; i < SizeOfArray(version); i++) version[i] = expectedVersion[i];
        const String name = "MathLib";
        const size_t nameSize = name.GetSize();
        for (uint8_t i = 0; i < SizeOfArray(ownerName); i++)
            ownerName[i] = groupName[i] = i < nameSize ? name.At(i) : '\0';
        for (uint8_t i = 0; i < SizeOfArray(deviceMajor); i++) deviceMajor[i] = deviceMinor[i] = '\0';
        return TARHeader::Create(path_, dataSize);
    }
}