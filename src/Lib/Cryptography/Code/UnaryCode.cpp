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

#include "UnaryCode.hpp"
#include "../../Bitmap.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    Array<uint8_t> UnaryCode::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        const size_t size = data.GetSize();
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(bool) || !size) return Array<uint8_t>();
        const bool symbol = key.data.AsT<bool>().Get();
        Bitmap ret;
        for (size_t i = 0; i < size; i++) {
            const uint8_t x = data.AtUnsafe(i);
            for (uint16_t j = 0; j < x; j++)
                if (!ret.Add(symbol)) return Array<uint8_t>();
            if (!ret.Add(!symbol)) return Array<uint8_t>();
        }
        Array<uint8_t> tmp = ret.GetArray();
        return tmp.Add(ret.GetLastByteSize()) ? tmp : Array<uint8_t>();
    }
    Array<uint8_t> UnaryCode::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        const size_t size = data.GetSize();
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(bool) || !size) return Array<uint8_t>();
        const bool symbol = key.data.AsT<bool>().Get();
        Bitmap bitmap = Bitmap(SubSequence<uint8_t>(data, Interval<size_t>(0, size - 1)), data.AtUnsafe(size - 1));
        const size_t bitmapSize = bitmap.GetSize();
        Array<uint8_t> ret;
        size_t pos = 0;
        size_t count = 0;
        for (size_t i = 0; i < bitmapSize; i++) {
            if (bitmap.AtUnsafe(i) == symbol) {
                count++;
                continue;
            }
            if (range.Contains(pos++) && !ret.Add(count)) return Array<uint8_t>();
            if (pos >= range.GetMax()) break;
            count = 0;
        }
        return ret;
    }
}