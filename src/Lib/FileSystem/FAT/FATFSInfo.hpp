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

#ifndef MathLib_FileSystem_FAT_FSInfo_H
#define MathLib_FileSystem_FAT_FSInfo_H
#include "FATExtendedBootRecord32.hpp"

namespace MathLib {
    struct FATFSInfo {
        static constexpr const char* expectedSignature1 = "RRaA";
        static constexpr const char* expectedSignature2 = "rrAa";
        static constexpr uint32_t expectedSignature3 = 0xaa550000;
        char signature1[4];
        uint64_t reserved1[60];
        char signature2[4];
        uint32_t lastFreeCluster;
        uint32_t firstAvailableCluster;
        uint32_t reserved2[3];
        uint32_t signature3;

        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] bool operator==(const FATFSInfo& other) const;
        [[nodiscard]] bool operator!=(const FATFSInfo& other) const;
    } __attribute__((packed));
}

#endif