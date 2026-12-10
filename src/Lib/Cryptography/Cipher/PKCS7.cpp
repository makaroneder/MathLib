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

#include "PKCS7.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"
#include "../../Interfaces/Sequence/ExtendedSequence.hpp"

namespace MathLib {
    Array<uint8_t> PKCS7::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(uint8_t)) return Array<uint8_t>();
        const uint8_t length = key.data.AsT<uint8_t>().Get();
        const size_t size = data.GetSize();
        uint8_t n = 1;
        while ((size + n) % length) n++;
        return CollectionToArray<uint8_t>(ExtendedSequence<uint8_t>(data, n, n));
    }
    Array<uint8_t> PKCS7::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        const size_t min = range.GetMin();
        const size_t max = range.GetMax();
        if (min >= max) return Array<uint8_t>();
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(uint8_t)) return Array<uint8_t>();
        const uint8_t paddingLength = key.data.AsT<uint8_t>().Get();
        const size_t size = data.GetSize();
        if (size <= paddingLength) return Array<uint8_t>();
        const size_t end = Min<size_t>(max, size - paddingLength);
        return min < end ? CollectionToArray<uint8_t>(SubSequence<uint8_t>(data, Interval<size_t>(min, end))) : Array<uint8_t>();
    }
}