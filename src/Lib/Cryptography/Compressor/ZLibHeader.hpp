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

#ifndef MathLib_Cryptography_Compressor_ZLibHeader_H
#define MathLib_Cryptography_Compressor_ZLibHeader_H
#include <stdint.h>

namespace MathLib {
    struct ZLibHeader {
        enum class CompressionMethod : uint8_t {
            Deflate = 8,
        };
        enum class DeflateLevel : uint8_t {
            Fastest = 0,
            Fast,
            Default,
            Slowest,
        };
        uint8_t compressionMethod : 4;
        uint8_t compressionInfo : 4;
        uint8_t checkBits : 5;
        bool dictionary : 1;
        uint8_t level : 2;

        ZLibHeader(void);
    } __attribute__((packed));
}

#endif