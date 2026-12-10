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

#ifndef TLS_EncryptionMethod_H
#define TLS_EncryptionMethod_H
#include "../Cryptography/OneWayCipher/HMAC.hpp"
#include "../Cryptography/Cipher.hpp"
#include "TLSCompressionMethod.hpp"
#include "TLSCipherSuite.hpp"

namespace MathLib {
    struct EncryptionMethod : Cipher {
        Array<uint8_t> macKey;
        Array<uint8_t> cipherKey;
        Array<uint8_t> cipherIV;
        TLSCipherSuite cipherSuite;
        TLSCompressionMethod compressionMethod;

        EncryptionMethod(void);
        EncryptionMethod(TLSCipherSuite cipherSuite, TLSCompressionMethod compressionMethod);
        EncryptionMethod(TLSCipherSuite cipherSuite, TLSCompressionMethod compressionMethod, const Array<uint8_t>& macKey, const Array<uint8_t>& cipherKey, const Array<uint8_t>& cipherIV);
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;
        [[nodiscard]] virtual Array<uint8_t> DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const override;
        [[nodiscard]] bool GeneratePreMasterSecretAndKeyExchange(Readable& readable, MathLib::Array<uint8_t>& preMasterSecret, MathLib::Array<uint8_t>& keyExchange) const;
        [[nodiscard]] bool IsNone(void) const;
        [[nodiscard]] bool RequiresCertificate(void) const;
        [[nodiscard]] uint8_t GetKeySize(void) const;
        [[nodiscard]] uint8_t GetMACSize(void) const;
        [[nodiscard]] uint8_t GetIVSize(void) const;
        [[nodiscard]] uint8_t GetBlockSize(void) const;
        [[nodiscard]] Cipher* GetCipher(Cipher*& tmpCipher, CipherKey& key) const;
        [[nodiscard]] OneWayCipher* GetHash(HMAC::BlockSize& blockSize, CipherKey& key) const;
    };
}

#endif