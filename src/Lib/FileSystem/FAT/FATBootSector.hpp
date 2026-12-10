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

#ifndef MathLib_FileSystem_FAT_BootSector_H
#define MathLib_FileSystem_FAT_BootSector_H
#include "FATExtendedBootRecord32.hpp"

namespace MathLib {
    struct FATBootSector {
        static constexpr uint16_t expectedSignature = 0xaa55;
        enum class Type : uint8_t {
            // TODO:
        };
        uint8_t jmp[3];
        char oem[8];
        uint16_t bytesPerSector;
        uint8_t sectorsPerCluster;
        uint16_t reservedSectors;
        uint8_t fatCount;
        uint16_t rootDirectoryEntries;
        uint16_t sectorCount16;
        Type type;
        uint16_t sectorsPerFAT;
        uint16_t sectorsPerTrack;
        uint16_t headCount;
        uint32_t hiddenSectorCount;
        uint32_t sectorCount32;
        union {
            struct {
                FATExtendedBootRecord ebr;
                uint8_t nonFAT32Code[28];
            };
            FATExtendedBootRecord32 ebr32;
        };
        uint8_t code[420];
        uint16_t signature;

        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] uint32_t GetSectorCount(void) const;
    } __attribute__((packed));
}

#endif