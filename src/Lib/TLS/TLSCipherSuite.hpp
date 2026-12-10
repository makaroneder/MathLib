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

#ifndef TLS_CipherSuite_H
#define TLS_CipherSuite_H
#include <stdint.h>

namespace MathLib {
    enum class TLSCipherSuite : uint16_t {
        None = 0x0000,
        DHE_DSS_AES_128_CBC_SHA = 0x0032,
        DHE_RSA_AES_128_CBC_SHA,
        DH_Anonymous_AES_128_CBC_SHA,
        DHE_DSS_AES_256_CBC_SHA = 0x0038,
        DHE_RSA_AES_256_CBC_SHA,
        DH_Anonymous_AES_256_CBC_SHA,
        DHE_DSS_AES_128_CBC_SHA256 = 0x0040,
        DHE_RSA_AES_128_CBC_SHA256 = 0x0067,
        DHE_DSS_AES_256_CBC_SHA256 = 0x006a,
        DHE_RSA_AES_256_CBC_SHA256,
        DH_Anonymous_AES_128_CBC_SHA256,
        DH_Anonymous_AES_256_CBC_SHA256,
    };
}

#endif