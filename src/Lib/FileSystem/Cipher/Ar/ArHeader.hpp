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

#ifndef MathLib_FileSystem_Cipher_Ar_Header_H
#define MathLib_FileSystem_Cipher_Ar_Header_H
#include "../../../Typedefs.hpp"

namespace MathLib {
    struct ArHeader {
        static constexpr uint16_t expectedSignature = 0x0a60;
        char name[16];
        char modificationTimestamp[12];
        char ownerID[6];
        char groupID[6];
        char mode[8];
        char size[10];
        uint16_t signature;

        ArHeader(void);
        ArHeader(const Sequence<char>& path, size_t dataSize);
        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] String GetName(void) const;
        [[nodiscard]] size_t GetSize(void) const;
    } __attribute__((packed));
}

#endif