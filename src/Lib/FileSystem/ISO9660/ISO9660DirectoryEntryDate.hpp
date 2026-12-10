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

#ifndef MathLib_FileSystem_ISO9660_DirectoryEntryDate_H
#define MathLib_FileSystem_ISO9660_DirectoryEntryDate_H
#include <stdint.h>

namespace MathLib {
    struct ISO9660DirectoryEntryDate {
        uint8_t yearSince1900;
        uint8_t month;
        uint8_t day;
        uint8_t hour;
        uint8_t minute;
        uint8_t second;
        uint8_t timeZoneOffset;

        ISO9660DirectoryEntryDate(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif