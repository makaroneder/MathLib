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

#ifndef MathLib_Cryptography_Cipher_SpecialCaseCipher_H
#define MathLib_Cryptography_Cipher_SpecialCaseCipher_H
#include "../Cipher.hpp"
#include "../../Expected.hpp"

namespace MathLib {
    template <typename T>
    struct SpecialCaseCipher : Cipher {
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
            const Expected<CipherKey> k = GetKey(key);
            return k.HasValue() ? base.Encrypt(data, k.Get()) : Array<uint8_t>();
        }
        [[nodiscard]] virtual Array<uint8_t> DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const override {
            const Expected<CipherKey> k = GetKey(key);
            return k.HasValue() ? base.DecryptPartial(data, k.Get(), range) : Array<uint8_t>();
        }
        [[nodiscard]] virtual Expected<CipherKey> GetKey(const CipherKey& baseKey) const = 0;

        private:
        T base;
    };
}

#endif