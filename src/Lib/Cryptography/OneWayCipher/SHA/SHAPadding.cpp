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

#include "SHAPadding.hpp"

namespace MathLib {
    Array<uint8_t> SHAPadding::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        Array<uint8_t> ret = CollectionToArray<uint8_t>(data);
        const uint64_t originalSize = ret.GetSize() * 8;
        if (!ret.Add(0x80)) return Array<uint8_t>();
        const uint8_t paddingLength = (56 - (ret.GetSize() % 64) + 64) % 64;
        for (uint8_t i = 0; i < paddingLength; i++)
            if (!ret.Add(0x00)) return Array<uint8_t>();
        for (uint8_t i = 0; i < sizeof(uint64_t); i++)
            if (!ret.Add(originalSize >> (56 - 8 * i))) return Array<uint8_t>();
        return ret;
    }
    Array<uint8_t> SHAPadding::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const size_t fullSize = data.GetSize();
        if (fullSize % 64) return Array<uint8_t>();
        uint64_t size = 0;
        for (uint8_t i = 0; i < sizeof(uint64_t); i++)
            size |= data.AtUnsafe(fullSize - sizeof(uint64_t) + i) << (56 - 8 * i);
        if (size % 8) return Array<uint8_t>();
        size /= 8;
        if (fullSize <= size + sizeof(uint64_t) || data.AtUnsafe(size) != 0x80) return Array<uint8_t>();
        const size_t start = range.GetMin();
        const size_t end = Min<size_t>(size, range.GetMax());
        if (start >= end) return Array<uint8_t>();
        const uint8_t paddingLength = fullSize - size - sizeof(uint64_t) - 1;
        if (paddingLength >= 64) return Array<uint8_t>();
        for (uint8_t i = 0; i < paddingLength; i++)
            if (data.AtUnsafe(size + i + 1)) return Array<uint8_t>();
        Array<uint8_t> ret = Array<uint8_t>(end - start);
        for (size_t i = start; i < end; i++) ret.AtUnsafe(i - start) = data.AtUnsafe(i);
        return ret;
    }
}