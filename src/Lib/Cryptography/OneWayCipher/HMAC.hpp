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

#ifndef MathLib_Cryptography_OneWayCipher_HMAC_H
#define MathLib_Cryptography_OneWayCipher_HMAC_H
#include "../OneWayCipher.hpp"

namespace MathLib {
    struct HMAC : OneWayCipher {
        static constexpr uint8_t outerPaddingValue = 0x5c;
        static constexpr uint8_t innerPaddingValue = 0x36;
        enum class BlockSize : size_t {
            MD5 = 64,
            SHA1 = MD5,
            SHA224 = MD5,
            SHA256 = MD5,
            SHA3512 = 72,
            SHA3384 = 104,
            SHA512224 = 128,
            SHA512256 = SHA512224,
            SHA384 = SHA512224,
            SHA512 = SHA512224,
            SHA3256 = 136,
            SHA3224 = 144,
        };

        HMAC(const OneWayCipher& hash);
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;

        private:
        const OneWayCipher& hash;
    };
}

#endif