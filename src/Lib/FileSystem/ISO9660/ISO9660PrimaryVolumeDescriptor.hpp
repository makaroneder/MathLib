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

#ifndef MathLib_FileSystem_ISO9660_PrimaryVolumeDescriptor_H
#define MathLib_FileSystem_ISO9660_PrimaryVolumeDescriptor_H
#include "ISO9660PrimaryVolumeDescriptorDate.hpp"
#include "ISO9660PathTableLocation.hpp"
#include "ISO9660VolumeDescriptor.hpp"
#include "ISO9660DirectoryEntry.hpp"

namespace MathLib {
    struct ISO9660PrimaryVolumeDescriptor : ISO9660VolumeDescriptor {
        uint8_t reserved1;
        char systemIdentifier[32];
        char volumeIdentifier[32];
        uint64_t reserved2;
        ISO9660LittleAndBigEndian<uint32_t> sectors;
        uint64_t reserved3[4];
        ISO9660LittleAndBigEndian<uint16_t> sizeOfSet;
        ISO9660LittleAndBigEndian<uint16_t> volumeNumber;
        ISO9660LittleAndBigEndian<uint16_t> bytesPerSector;
        ISO9660LittleAndBigEndian<uint32_t> bytesPerPathTable;
        ISO9660LittleAndBigEndian<ISO9660PathTableLocation> pathTable;
        ISO9660DirectoryEntry root;
        char volumeSetIdentifier[128];
        char publisherIdentifier[128];
        char dataPreparerIdentifier[128];
        char applicationIdentifier[128];
        char copyrightPath[37];
        char abstractPath[37];
        char bibliographicPath[37];
        ISO9660PrimaryVolumeDescriptorDate creationDate;
        ISO9660PrimaryVolumeDescriptorDate modificationDate;
        ISO9660PrimaryVolumeDescriptorDate expirationDate;
        ISO9660PrimaryVolumeDescriptorDate effectiveDate;
        uint8_t fileStructureVersion;
        uint8_t reserved4;
        uint8_t osSpecific[512];
        uint8_t reserved5[653];

        ISO9660PrimaryVolumeDescriptor(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif