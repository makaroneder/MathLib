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

#ifndef TLS_H
#define TLS_H
#include "TLSRandom.hpp"
#include "TLSRecordHeader.hpp"
#include "EncryptionMethod.hpp"
#include "../Interfaces/RWDevice.hpp"
#include "TLSSignatureAndHashAlgorithm.hpp"

namespace MathLib {
    struct TLS : RWDevice {
        static constexpr uint16_t version = 0x0303;
        static constexpr TLSCipherSuite supportedCipherSuites[] = {
            TLSCipherSuite::DHE_RSA_AES_256_CBC_SHA256,
            TLSCipherSuite::DHE_DSS_AES_256_CBC_SHA256,
            TLSCipherSuite::DH_Anonymous_AES_256_CBC_SHA256,
            TLSCipherSuite::DHE_RSA_AES_256_CBC_SHA,
            TLSCipherSuite::DHE_DSS_AES_256_CBC_SHA,
            TLSCipherSuite::DH_Anonymous_AES_256_CBC_SHA,
            TLSCipherSuite::DHE_RSA_AES_128_CBC_SHA256,
            TLSCipherSuite::DHE_DSS_AES_128_CBC_SHA256,
            TLSCipherSuite::DH_Anonymous_AES_128_CBC_SHA256,
            TLSCipherSuite::DHE_RSA_AES_128_CBC_SHA,
            TLSCipherSuite::DHE_DSS_AES_128_CBC_SHA,
            TLSCipherSuite::DH_Anonymous_AES_128_CBC_SHA,
        };
        static constexpr TLSCompressionMethod supportedCompressionMethods[] = {
            TLSCompressionMethod::None,
        };
        static TLSSignatureAndHashAlgorithm supportedSignatureAndHashAlgorithms[];

        TLS(RWDevice& base);
        [[nodiscard]] virtual size_t ReadSizedBuffer(void* buffer, size_t size) override;
        [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) override;
        [[nodiscard]] virtual bool Skip(size_t size) override;
        [[nodiscard]] bool PerformHandshake(const Collection<char>& host);

        private:
        Array<uint8_t> dataBuffer;
        RWDevice& base;
        EncryptionMethod writeEncryption;
        EncryptionMethod readEncryption;
        uint64_t writeSequenceNumber;
        uint64_t readSequenceNumber;
        TLSRecordHeader::Type mode;
    };
}

#endif