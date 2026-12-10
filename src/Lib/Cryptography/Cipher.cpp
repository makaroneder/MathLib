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

#include "Cipher.hpp"

namespace MathLib {
    Array<Array<uint8_t>> Cipher::CreateSignature(const Sequence<uint8_t>& hash, const CipherKey& key) const {
        return MakeArray<Array<uint8_t>>(Encrypt(hash, key));
    }
    bool Cipher::VerifySignature(const Sequence<Array<uint8_t>>& signature, const Sequence<uint8_t>& hash, const CipherKey& key) const {
        return signature.GetSize() == 1 && Decrypt(signature.AtUnsafe(0), key) == hash;
    }
    Array<uint8_t> Cipher::Decrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        return DecryptPartial(data, key, Interval<size_t>(0, SIZE_MAX));
    }
}