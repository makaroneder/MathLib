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

#include "SYSVChecksum.hpp"

namespace MathLib {
    Array<uint8_t> SYSVChecksum::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const size_t size = data.GetSize();
        uint32_t sum = 0;
        for (size_t i = 0; i < size; i++) sum += data.AtUnsafe(i);
        const uint32_t tmp = (uint16_t)sum + sum / (UINT16_MAX + 1);
        const uint16_t ret = (uint16_t)tmp + tmp / (UINT16_MAX + 1);
        return Array<uint8_t>((const uint8_t*)&ret, sizeof(uint16_t));
    }
}