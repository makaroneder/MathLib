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

#ifndef MathLib_FileSystem_ISO9660_PrimaryVolumeDescriptorDate_H
#define MathLib_FileSystem_ISO9660_PrimaryVolumeDescriptorDate_H
#include <stdint.h>

namespace MathLib {
    struct ISO9660PrimaryVolumeDescriptorDate {
        char year[4];
        char month[2];
        char day[2];
        char hour[2];
        char minute[2];
        char second[2];
        char hundredthsOfSecond[2];
        uint8_t timeZoneOffset;

        ISO9660PrimaryVolumeDescriptorDate(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif