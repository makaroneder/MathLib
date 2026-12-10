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

#include "TLSPRF.hpp"
#include "../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    TLSPRF::TLSPRF(const HMAC& hmac, HMAC::BlockSize blockSize, const CipherKey& hashKey) : hashKey(hashKey), hmac(hmac), blockSize(blockSize) {}
    Array<uint8_t> TLSPRF::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.CheckChildrenSize(3)) return Array<uint8_t>();
        if (!key.children.AtUnsafe(0).CheckDataSize(sizeof(size_t))) return Array<uint8_t>();
        const CipherKey hmacKey = CipherKey(MakeArray<CipherKey>(
            CipherKey(ByteArray::ToByteArray<HMAC::BlockSize>(blockSize)),
            CipherKey(key.children.AtUnsafe(1).data),
            hashKey
        ));
        const size_t size = key.children.AtUnsafe(0).data.AsT<size_t>().Get();
        Array<uint8_t> label = CollectionToArray<uint8_t>(data);
        if (!label.AddSequence(key.children.AtUnsafe(2).data)) return Array<uint8_t>();
        Array<uint8_t> prev = label;
        Array<uint8_t> ret;
        while (ret.GetSize() < size) {
            prev = hmac.Encrypt(prev, hmacKey);
            Array<uint8_t> tmp = prev;
            if (!tmp.AddSequence(label) || !ret.AddSequence(hmac.Encrypt(tmp, hmacKey))) return Array<uint8_t>();
        }
        if (ret.GetSize() == size) return ret;
        return CollectionToArray<uint8_t>(SubSequence<uint8_t>(ret, Interval<size_t>(0, size)));
    }
}