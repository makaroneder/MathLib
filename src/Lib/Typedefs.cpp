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

#include "Typedefs.hpp"

namespace MathLib {
    num_t eps = 1e-3;

    String CollectionToString(const Sequence<char>& sequence) {
        const size_t size = sequence.GetSize();
        String ret;
        for (size_t i = 0; i < size; i++) ret += sequence.AtUnsafe(i);
        return ret;
    }
    uint8_t StringToU4(char chr) {
        switch (chr) {
            case '0' ... '9': return chr - '0';
            case 'a' ... 'f': return chr - 'a' + 0xa;
            case 'A' ... 'F': return chr - 'A' + 0xa;
            default: return UINT8_MAX;
        }
    }
    uint8_t StringToU8(char a, char b) {
        return b ? (StringToU4(a) << 4) | StringToU4(b) : StringToU4(a);
    }
    uint64_t StringToU64(const Sequence<char>& str) {
        const size_t size = str.GetSize();
        uint64_t ret = 0;
        for (size_t i = 0; i < size; i++)
            ret = (ret << 4) | StringToU4(str.AtUnsafe(i));
        return ret;
    }
}
MathLib::String operator""_M(const char* str, size_t size) {
    (void)size;
    return MathLib::String(str);
}
MathLib::String operator""_M(char chr) {
    return MathLib::String(chr);
}