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

#include "PolyalphabeticCipher.hpp"
#include "../../Interfaces/Sequence/WrapSequence.hpp"

namespace MathLib {
    Array<uint8_t> PolyalphabeticCipher::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (key.type != CipherKey::Type::Normal || key.data.IsEmpty()) return Array<uint8_t>();
        const size_t size = data.GetSize();
        const WrapSequence<uint8_t> wrap = WrapSequence<uint8_t>(key.data, size);
        Array<uint8_t> ret = Array<uint8_t>(size);
        for (size_t i = 0; i < size; i++) ret.AtUnsafe(i) = data.AtUnsafe(i) + wrap.AtUnsafe(i);
        return ret;
    }
    Array<uint8_t> PolyalphabeticCipher::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        if (key.type != CipherKey::Type::Normal || key.data.IsEmpty()) return Array<uint8_t>();
        const size_t size = data.GetSize();
        const size_t start = range.GetMin();
        const size_t end = Min<size_t>(size, range.GetMax());
        if (start >= end) return Array<uint8_t>();
        const WrapSequence<uint8_t> wrap = WrapSequence<uint8_t>(key.data, size);
        Array<uint8_t> ret = Array<uint8_t>(end - start);
        for (size_t i = start; i < end; i++) ret.AtUnsafe(i - start) = data.AtUnsafe(i) - wrap.AtUnsafe(i);
        return ret;
    }
}