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

#ifndef MathLib_FileSystem_Cipher_TAR_Header_H
#define MathLib_FileSystem_Cipher_TAR_Header_H
#include "../../../Typedefs.hpp"

namespace MathLib {
    struct TARHeader {
        enum class Type : char {
            Normal = '0',
            HardLink,
            UstarSymbolicLink,
            UstarCharDevice,
            UstarBlockDevice,
            UstarDirectory,
            UstarPipe,
            UstarContiguousFile,
            GNUNormal = UstarContiguousFile,
            GNUDirectory = 'D',
            GNULongLinkName1,
            GNULongLinkName2,
            GNUPrevFileContinuation = 'M',
            GNUFilesToRename,
            GNUSparse = 'S',
            GNUHeaderName = 'V',
            UstarGlobalExtendedHeader = 'g',
            UstarExtendedHeader = 'x',
        };
        char path[100];
        char mode[8];
        char ownerID[8];
        char groupID[8];
        char size[12];
        char lastModificationTime[12];
        char checksum[8];
        Type type;
        char linkedPath[100];

        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] size_t GetChecksum(void) const;
        [[nodiscard]] String GetName(void) const;
        [[nodiscard]] size_t GetSize(void) const;
        [[nodiscard]] static size_t PaddSize(size_t size);
        [[nodiscard]] bool Create(const Sequence<char>& path, size_t dataSize);
    } __attribute__((packed));
}

#endif