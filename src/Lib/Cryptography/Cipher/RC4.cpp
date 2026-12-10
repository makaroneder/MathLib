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

#include "RC4.hpp"
#include "../../Interfaces/Sequence/FixedSizeCollection.hpp"

namespace MathLib {
    CipherKey RC4::GenerateKey(const CipherKey& key) {
        if (key.type != CipherKey::Type::Normal || key.data.IsEmpty()) return CipherKey();
        const size_t keySize = key.data.GetSize();
        FixedSizeCollection<uint8_t, 256> ret;
        for (uint16_t i = 0; i < ret.GetSize(); i++) ret.AtUnsafe(i) = i;
        uint8_t j = 0;
        for (uint16_t i = 0; i < ret.GetSize(); i++) {
            j += ret.AtUnsafe(i) + key.data.AtUnsafe(i % keySize);
            if (!ret.SwapUnsafe(i, j)) return CipherKey();
        }
        return CipherKey(ret);
    }
    Array<uint8_t> RC4::Convert(const Sequence<uint8_t>& data, const CipherKey& key, size_t limit) const {
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != 256) return Array<uint8_t>();
        const size_t size = Min<size_t>(data.GetSize(), limit);
        Array<uint8_t> keyData = CollectionToArray<uint8_t>(key.data);
        uint8_t i = 0;
        uint8_t j = 0;
        Array<uint8_t> ret = size;
        for (size_t k = 0; k < size; k++) {
            j += keyData.AtUnsafe(++i);
            if (!keyData.SwapUnsafe(i, j)) return Array<uint8_t>();
            ret.AtUnsafe(k) = data.AtUnsafe(k) ^ keyData.AtUnsafe((uint8_t)(keyData.AtUnsafe(i) + keyData.AtUnsafe(j)));
        }
        return ret;
    }
}