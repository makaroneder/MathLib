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

#include "ISO9660DirectoryEntry.hpp"

namespace MathLib {
    ISO9660DirectoryEntry::ISO9660DirectoryEntry(void) : length(0), extendedAttributeRecordLength(0), extent(), bytesPerExtent(), date(), hidden(false), directory(false), associatedFile(false), formatInformationInExtendedAttributeRecord(false), permissionsInExtendedAttributeRecord(false), reserved(0), notFinalDirectory(false), interleaveUnitSize(0), interleaveGapSize(0), volumeNumber(), nameLength(0), name() {}
    bool ISO9660DirectoryEntry::IsValid(void) const {
        return length && date.IsValid();
    }
    String ISO9660DirectoryEntry::GetName(void) const {
        if (nameLength == 1) {
            if (!name[0]) return ".";
            if (name[0] == 0x01) return "..";
        }
        String ret;
        for (uint8_t i = 0; i < nameLength && name[i] != ';'; i++) ret += name[i];
        return ret;
    }
    bool ISO9660DirectoryEntry::operator==(const ISO9660DirectoryEntry& other) const {
        return GetName() == other.GetName();
    }
    bool ISO9660DirectoryEntry::operator!=(const ISO9660DirectoryEntry& other) const {
        return !(*this == other);
    }
}