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

#include "ELFHeader.hpp"

namespace MathLib {
    bool ELFHeader::IsValid(void) const {
        return *(const uint32_t*)signature == *(const uint32_t*)expectedSignature && version == expectedVersion && bitMode != BitMode::Invalid && endianness != Endianness::Invalid;
    }
    bool ELFHeader::operator==(const ELFHeader& other) const {
        return *(const uint32_t*)signature == *(const uint32_t*)other.signature && bitMode == other.bitMode && endianness == other.endianness && headerVersion == other.headerVersion && abi == other.abi && abiVersion == other.abiVersion && type == other.type && arch == other.arch && version == other.version && entry == other.entry && programHeader == other.programHeader && sectionHeader == other.sectionHeader && flags == other.flags && headerSize == other.headerSize && programHeaderEntrySize == other.programHeaderEntrySize && programHeaderEntries == other.programHeaderEntries && sectionHeaderEntrySize == other.sectionHeaderEntrySize && sectionHeaderEntries == other.sectionHeaderEntries && stringTable == other.stringTable;
    }
    bool ELFHeader::operator!=(const ELFHeader& other) const {
        return !(*this == other);
    }
}