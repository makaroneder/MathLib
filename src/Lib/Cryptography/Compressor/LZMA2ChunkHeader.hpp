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

#ifndef MathLib_Cryptography_Compressor_LZMA2ChunkHeader_H
#define MathLib_Cryptography_Compressor_LZMA2ChunkHeader_H
#include <stdint.h>

namespace MathLib {
    struct LZMA2ChunkHeader {
        enum class ResetType : uint8_t {
            None = 0b00,
            State,
            StateAndProperties,
            StatePropertiesAndDictionary,
        };
        uint8_t uncompressedSizeFrom16To20Minus1 : 5;
        uint8_t reset : 2;
        bool reserved : 1;
    } __attribute__((packed));
}

#endif