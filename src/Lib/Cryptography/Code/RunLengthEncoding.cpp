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

#include "RunLengthEncoding.hpp"

namespace MathLib {
    Array<uint8_t> RunLengthEncoding::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        const size_t size = data.GetSize();
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(bool) || !size) return Array<uint8_t>();
        const bool sizeFirst = key.data.AsT<bool>().Get();
        Array<uint8_t> ret;
        uint8_t prev = data.AtUnsafe(0);
        uint8_t count = 0;
        for (size_t i = 1; i < size; i++) {
            const uint8_t tmp = data.AtUnsafe(i);
            if (prev != tmp || count == UINT8_MAX) {
                if (sizeFirst) Swap<uint8_t>(count, prev);
                if (!ret.Add(prev) || !ret.Add(count)) return Array<uint8_t>();
                count = 0;
                prev = tmp;
            }
            else count++;
        }
        if (sizeFirst) Swap<uint8_t>(count, prev);
        return ret.Add(prev) && ret.Add(count) ? ret : Array<uint8_t>();
    }
    Array<uint8_t> RunLengthEncoding::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        const size_t size = data.GetSize();
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(bool) || !size) return Array<uint8_t>();
        const bool sizeFirst = key.data.AsT<bool>().Get();
        Array<uint8_t> ret;
        size_t pos = 0;
        for (size_t i = 0; i < size; i += 2) {
            const uint8_t count = data.AtUnsafe(i + !sizeFirst);
            const uint8_t x = data.AtUnsafe(i + sizeFirst);
            bool end = false;
            for (uint16_t j = 0; j <= count; j++) {
                if (range.Contains(pos++) && !ret.Add(x)) return Array<uint8_t>();
                if (pos >= range.GetMax()) {
                    end = true;
                    break;
                }
            }
            if (end) break;
        }
        return ret;
    }
}