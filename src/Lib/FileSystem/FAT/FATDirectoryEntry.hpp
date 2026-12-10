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

#ifndef MathLib_FileSystem_FAT_DirectoryEntry_H
#define MathLib_FileSystem_FAT_DirectoryEntry_H
#include "../../Typedefs.hpp"

namespace MathLib {
    struct FATDirectoryEntry {
        static constexpr char unusedEntry = 0xeb;
        char name[11];
        bool readOnly : 1;
        bool hidden : 1;
        bool system : 1;
        bool volumeID : 1;
        bool directory : 1;
        bool archive : 1;
        uint16_t reserved : 10;
        uint8_t creationTime;
        uint32_t time;
        uint16_t lastAccessedDate;
        uint16_t highCluster;
        uint32_t lastModificationTime;
        uint16_t lowCluster;
        uint32_t size;

        FATDirectoryEntry(void);
        [[nodiscard]] bool IsLongFileName(void) const;
        [[nodiscard]] String GetName(void) const;
        [[nodiscard]] uint32_t GetCluster(void) const;
        void SetCluster(uint32_t cluster);
        [[nodiscard]] bool operator==(const FATDirectoryEntry& other) const;
        [[nodiscard]] bool operator!=(const FATDirectoryEntry& other) const;
    } __attribute__((packed));
}

#endif