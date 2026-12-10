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

#include "InternetChecksum.hpp"

namespace MathLib {
    uint16_t InternetChecksum::Get(const Sequence<uint8_t>& data) const {
        const size_t size = data.GetSize();
        uint8_t buff[2];
        uint32_t ret = 0;
        for (size_t i = 0; i < size; i += 2)  {
            buff[0] = data.AtUnsafe(i);
            buff[1] = data.AtUnsafe(i + 1);
            ret += *(const uint16_t*)buff;
        }
        if (size % 2) ret += data.AtUnsafe(size - 1);
        while (ret >> 16) ret = (uint16_t)ret + (ret >> 16);
        return ~ret;
    }
    Array<uint8_t> InternetChecksum::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const uint16_t ret = Get(data);
        return Array<uint8_t>((const uint8_t*)&ret, sizeof(uint16_t));
    }
}