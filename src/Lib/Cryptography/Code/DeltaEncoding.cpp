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

#include "DeltaEncoding.hpp"

namespace MathLib {
    Array<uint8_t> DeltaEncoding::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const size_t size = data.GetSize();
        uint8_t prev = 0;
        Array<uint8_t> ret = Array<uint8_t>(size);
        for (size_t i = 0; i < size; i++) {
            const uint8_t tmp = data.AtUnsafe(i);
            ret.AtUnsafe(i) = tmp - prev;
            prev = tmp;
        }
        return ret;
    }
    Array<uint8_t> DeltaEncoding::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const size_t size = data.GetSize();
        const size_t start = range.GetMin();
        const size_t end = Min<size_t>(range.GetMax(), size);
        uint8_t prev = 0;
        Array<uint8_t> ret = Array<uint8_t>(end - start);
        for (size_t i = 0; i < end; i++) {
            prev += data.AtUnsafe(i);
            if (i >= start) ret.AtUnsafe(i - start) = prev;
        }
        return ret;
    }
}