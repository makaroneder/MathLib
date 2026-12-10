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

#ifndef MathLib_Cryptography_Compressor_XZ_Flags_H
#define MathLib_Cryptography_Compressor_XZ_Flags_H
#include "../../../Interfaces/Sequence/ExternArray.hpp"

namespace MathLib {
    struct XZFlags {
        enum class CheckType : uint8_t {
            None = 0,
            CRC32,
            CRC64 = 4,
            SHA256 = 10,
        };
        uint8_t flags1;
        uint8_t checkType : 4;
        uint8_t flags2 : 4;

        XZFlags(void);
        XZFlags(CheckType type);
        [[nodiscard]] static uint8_t GetSizeOfCheck(CheckType type);
        [[nodiscard]] ExternArray<uint8_t> GetFlags(void) const;
        [[nodiscard]] bool operator==(const XZFlags& other) const;
        [[nodiscard]] bool operator!=(const XZFlags& other) const;
    } __attribute__((packed));
}

#endif