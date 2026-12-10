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

#ifndef MathLib_FileSystem_Cipher_TAR_UnixStandard_Header_H
#define MathLib_FileSystem_Cipher_TAR_UnixStandard_Header_H
#include "../ExtendedTARHeader.hpp"

namespace MathLib {
    struct UnixStandardTARHeader : ExtendedTARHeader {
        static constexpr const char* expectedSignature = "ustar";
        static constexpr const char* expectedVersion = "00";
        char pathPrefix[155];
        uint32_t reserved[3];

        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] String GetName(void) const;
        [[nodiscard]] bool Create(const Sequence<char>& path, size_t dataSize);
    } __attribute__((packed));
}

#endif