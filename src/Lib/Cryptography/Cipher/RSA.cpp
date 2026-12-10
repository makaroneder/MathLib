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

#include "RSA.hpp"
#include "../../BigInt/NaturalNumber.hpp"

namespace MathLib {
    Array<uint8_t> RSA::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.CheckChildrenSize(2)) return Array<uint8_t>();
        const NaturalNumber mod = key.children.AtUnsafe(0).data;
        const NaturalNumber nat = data;
        if (mod.LessThanEqual(nat)) return Array<uint8_t>();
        return nat.ModularExponentiation(key.children.AtUnsafe(1).data, mod).data;
    }
    Array<uint8_t> RSA::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        if (!key.CheckChildrenSize(2)) return Array<uint8_t>();
        const NaturalNumber nat = data;
        const Array<uint8_t> ret = nat.ModularExponentiation(key.children.AtUnsafe(1).data, key.children.AtUnsafe(0).data).data;
        const size_t start = range.GetMin();
        const size_t end = Min<size_t>(ret.GetSize(), range.GetMax());
        return start < end ? Array<uint8_t>(ret.GetValue() + start, end - start) : Array<uint8_t>();
    }
}