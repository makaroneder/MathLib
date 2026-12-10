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

#ifndef MathLib_FileSystem_ISO9660_DirectoryEntry_H
#define MathLib_FileSystem_ISO9660_DirectoryEntry_H
#include "ISO9660LittleAndBigEndian.hpp"
#include "ISO9660DirectoryEntryDate.hpp"
#include "../../Typedefs.hpp"

namespace MathLib {
    struct ISO9660DirectoryEntry {
        uint8_t length;
        uint8_t extendedAttributeRecordLength;
        ISO9660LittleAndBigEndian<uint32_t> extent;
        ISO9660LittleAndBigEndian<uint32_t> bytesPerExtent;
        ISO9660DirectoryEntryDate date;
        bool hidden : 1;
        bool directory : 1;
        bool associatedFile : 1;
        bool formatInformationInExtendedAttributeRecord : 1;
        bool permissionsInExtendedAttributeRecord : 1;
        uint8_t reserved : 2;
        bool notFinalDirectory : 1;
        uint8_t interleaveUnitSize;
        uint8_t interleaveGapSize;
        ISO9660LittleAndBigEndian<uint16_t> volumeNumber;
        uint8_t nameLength;
        char name[0];

        ISO9660DirectoryEntry(void);
        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] String GetName(void) const;
        [[nodiscard]] bool operator==(const ISO9660DirectoryEntry& other) const;
        [[nodiscard]] bool operator!=(const ISO9660DirectoryEntry& other) const;
    } __attribute__((packed));
}

#endif