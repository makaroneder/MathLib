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

#ifndef MathLib_Cryptography_Cipher_H
#define MathLib_Cryptography_Cipher_H
#include "../Interval.hpp"
#include "Signature.hpp"

namespace MathLib {
    struct Cipher : OneWayCipher, Signature {
        [[nodiscard]] virtual Array<uint8_t> DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const = 0;
        [[nodiscard]] virtual Array<Array<uint8_t>> CreateSignature(const Sequence<uint8_t>& hash, const CipherKey& key) const override;
        [[nodiscard]] virtual bool VerifySignature(const Sequence<Array<uint8_t>>& signature, const Sequence<uint8_t>& hash, const CipherKey& key) const override;
        [[nodiscard]] Array<uint8_t> Decrypt(const Sequence<uint8_t>& data, const CipherKey& key) const;
        template <typename T>
        Array<T> CheckEncryption(const Sequence<T>& data, const CipherKey& encryptionKey, const CipherKey& decryptionKey) const {
            return DecryptT<T>(EncryptT<T>(data, encryptionKey), decryptionKey);
        }
        template <typename T>
        Array<T> CheckEncryption(const Sequence<T>& data, const CipherKey& key) const {
            return DecryptT<T>(EncryptT<T>(data, key), key);
        }
        template <typename T>
        bool TestEncryption(const Sequence<T>& data, const CipherKey& key) const {
            return CheckEncryption(data, key) == data;
        }
        template <typename T>
        bool TestEncryption(const Sequence<T>& data, const CipherKey& encryptionKey, const CipherKey& decryptionKey) const {
            return CheckEncryption(data, encryptionKey, decryptionKey) == data;
        }
        template <typename T>
        [[nodiscard]] Array<T> DecryptT(const Sequence<uint8_t>& data, const CipherKey& key) const {
            const Array<uint8_t> ret = Decrypt(data, key);
            const size_t size = ret.GetSize();
            return size % sizeof(T) ? Array<T>() : Array<T>((const T*)ret.GetValue(), size / sizeof(T));
        }
    };
}

#endif