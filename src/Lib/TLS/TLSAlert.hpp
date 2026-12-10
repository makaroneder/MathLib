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

#ifndef TLS_Alert_H
#define TLS_Alert_H
#include <stdint.h>

namespace MathLib {
    struct TLSAlert {
        enum class Level : uint8_t {
            Warning = 0x01,
            Fatal,
        };
        enum class Description : uint8_t {
            CloseNotify = 0x00,
            UnexpectedMessage = 0x0a,
            BadRecordMAC = 0x14,
            DecryptionFailed,
            RecordOverflow,
            DecompressionFailure = 0x1e,
            HandshakeFailure = 0x28,
            NoCertificate,
            BadCertificate,
            UnsupportedCertificate,
            CertificateRevoked,
            CertificateExpired,
            CertificateUnknown,
            IllegalParameter,
            UnknownCA,
            AccessDenied,
            DecodeError,
            DecryptError,
            ExportRestriction = 0x3c,
            ProtocolVersion = 0x46,
            InsufficientSecurity,
            InternalError = 0x50,
            UserCanceled = 0x5a,
            NoRenegotiation = 0x64,
            UnsupportedExtension = 0x6e,
        };

        Level level;
        Description description;
    } __attribute__((packed));
}

#endif