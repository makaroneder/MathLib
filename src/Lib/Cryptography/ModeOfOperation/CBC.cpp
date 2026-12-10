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

#include "CBC.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    CBC::CBC(const Cipher& cipher) : cipher(cipher) {}
    Array<uint8_t> CBC::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (key.type != CipherKey::Type::MultiKey || key.children.GetSize() != 2) return Array<uint8_t>();
        const CipherKey key1 = key.children.AtUnsafe(0);
        if (key1.type != CipherKey::Type::Normal) return Array<uint8_t>();
        const CipherKey key2 = key.children.AtUnsafe(1);
        const size_t size = data.GetSize();
        Array<uint8_t> prev = key1.data.GetArray();
        const size_t blockSize = prev.GetSize();
        if (size % blockSize) return Array<uint8_t>();
        Array<uint8_t> ret;
        for (size_t i = 0; i < size; i += blockSize) {
            for (size_t j = 0; j < blockSize; j++) prev.AtUnsafe(j) ^= data.AtUnsafe(i + j);
            prev = cipher.Encrypt(prev, key2);
            if (prev.GetSize() != blockSize || !ret.AddSequence(prev)) return Array<uint8_t>();
        }
        return ret;
    }
    Array<uint8_t> CBC::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        if (key.type != CipherKey::Type::MultiKey || key.children.GetSize() != 2) return Array<uint8_t>();
        const size_t min = range.GetMin();
        const size_t max = range.GetMax();
        if (min >= max) return Array<uint8_t>();
        const CipherKey key1 = key.children.AtUnsafe(0);
        if (key1.type != CipherKey::Type::Normal) return Array<uint8_t>();
        const CipherKey key2 = key.children.AtUnsafe(1);
        const size_t size = data.GetSize();
        Array<uint8_t> prev = key1.data.GetArray();
        const size_t blockSize = prev.GetSize();
        if (size % blockSize) return Array<uint8_t>();
        Array<uint8_t> ret;
        for (size_t i = 0; i < size; i += blockSize) {
            const Array<uint8_t> tmp = prev;
            for (size_t j = 0; j < blockSize; j++) prev.AtUnsafe(j) = data.AtUnsafe(i + j);
            Array<uint8_t> decrypted = cipher.Decrypt(prev, key2);
            if (decrypted.GetSize() != blockSize) return Array<uint8_t>();
            for (size_t j = 0; j < blockSize; j++) decrypted.AtUnsafe(j) ^= tmp.AtUnsafe(j);
            if (!ret.AddSequence(decrypted)) return Array<uint8_t>();
        }
        const size_t end = Min<size_t>(max, size);
        return min < end ? CollectionToArray<uint8_t>(SubSequence<uint8_t>(ret, Interval<size_t>(min, end))) : Array<uint8_t>();
    }
}