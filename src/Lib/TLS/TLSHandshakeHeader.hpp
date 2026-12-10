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

#ifndef TLS_HandshakeHeader_H
#define TLS_HandshakeHeader_H
#include "Int24.hpp"

namespace MathLib {
    struct TLSHandshakeHeader {
        enum class Type : uint8_t {
            HelloRequest = 0x00,
            ClientHello,
            ServerHello,
            Certificate = 0x0b,
            ServerKeyExchange,
            CertificateRequest,
            ServerHelloDone,
            CertificateVerify,
            ClientKeyExchange,
            Finished = 0x14,
            CertificateURL,
            CertificateStatus,
        };
        Type type;
        Int24 size;

        TLSHandshakeHeader(void);
        TLSHandshakeHeader(Type type, Int24 size);
    } __attribute__((packed));
}

#endif