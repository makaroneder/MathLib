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

#include "../../Interfaces/Sequence/TransformSequence.hpp"
#include "../../Interfaces/Sequence/ExtendedSequence.hpp"
#include "../../Interfaces/Sequence/SequenceUnion.hpp"
#include "../../Interfaces/FunctionT.hpp"
#include "HMAC.hpp"

namespace MathLib {
    HMAC::HMAC(const OneWayCipher& hash) : hash(hash) {}
    Array<uint8_t> HMAC::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.CheckChildrenSize(3)) return Array<uint8_t>();
        const CipherKey key1 = key.children.AtUnsafe(0);
        if (!key1.CheckDataSize(sizeof(BlockSize))) return Array<uint8_t>();
        const BlockSize blockSize = key1.data.AsT<BlockSize>().Get();
        const CipherKey key2 = key.children.AtUnsafe(1);
        if (key2.type != CipherKey::Type::Normal) return Array<uint8_t>();
        const CipherKey key3 = key.children.AtUnsafe(2);
        const Array<uint8_t> hashedKey = key2.data.GetSize() <= (size_t)blockSize ? key2.data.GetArray() : hash.Encrypt(key2.data, key3);
        const ExtendedSequence<uint8_t> blockSizedKey = ExtendedSequence<uint8_t>(hashedKey, 0, (size_t)blockSize - hashedKey.GetSize());
        const Function<uint8_t, uint8_t>& innerPaddingFunction = MakeFunctionT<uint8_t, uint8_t>([](uint8_t x) -> uint8_t {
            return x ^ innerPaddingValue;
        });
        const TransformSequence<uint8_t, uint8_t> innerPadding = TransformSequence<uint8_t, uint8_t>(blockSizedKey, innerPaddingFunction);
        const SequenceUnion<uint8_t> seqUnion1 = SequenceUnion<uint8_t>(innerPadding, data);
        const Function<uint8_t, uint8_t>& outerPaddingFunction = MakeFunctionT<uint8_t, uint8_t>([](uint8_t x) -> uint8_t {
            return x ^ outerPaddingValue;
        });
        const TransformSequence<uint8_t, uint8_t> outerPadding = TransformSequence<uint8_t, uint8_t>(blockSizedKey, outerPaddingFunction);
        const Array<uint8_t> arr = hash.Encrypt(seqUnion1, key3);
        const SequenceUnion<uint8_t> seqUnion2 = SequenceUnion<uint8_t>(outerPadding, arr);
        return hash.Encrypt(seqUnion2, key3);
    }
}