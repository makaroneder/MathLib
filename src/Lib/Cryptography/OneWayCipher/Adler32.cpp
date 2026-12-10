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

#include "Adler32.hpp"

namespace MathLib {
    uint32_t Adler32::Get(const Sequence<uint8_t>& data) const {
        uint32_t a = 1;
        uint32_t b = 0;
        const size_t size = data.GetSize();
        for (size_t i = 0; i < size; i++) {
            a = (a + data.At(i)) % modulo;
            b = (b + a) % modulo;
        }
        return (b << 16) | a;
    }
    Array<uint8_t> Adler32::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const uint32_t ret = Get(data);
        return Array<uint8_t>((const uint8_t*)&ret, sizeof(uint32_t));
    }
}