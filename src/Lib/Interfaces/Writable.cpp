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

#include "Writable.hpp"

namespace MathLib {
    bool Writable::WriteBuffer(const void* buffer, size_t size) {
        return WriteSizedBuffer(buffer, size) == size;
    }
    bool Writable::Puts(const Collection<char>& str) {
        return WriteBuffer(str.GetValue(), str.GetSize());
    }
    bool Writable::Puts(const Sequence<char>& str) {
        const size_t size = str.GetSize();
        char buff[size];
        for (size_t i = 0; i < size; i++) buff[i] = str.AtUnsafe(i);
        return WriteBuffer(buff, size);
    }
    bool Writable::Puts(const char* str) {
        if (!str) return true;
        size_t size = 0;
        while (str[size]) size++;
        return WriteBuffer(str, size);
    }
    bool Writable::Puts(char chr) {
        return WriteBuffer(&chr, sizeof(char));
    }
    bool Writable::WriteBigEndianBuffer16(const void* buffer, size_t size) {
        const uint16_t* const buffer16 = (const uint16_t*)buffer;
        for (size_t i = 0; i < size; i++)
            if (!Write<uint16_t>(SwapEndian16(buffer16[i]))) return false;
        return true;
    }
    bool Writable::WriteBigEndian16(uint16_t value) {
        return Write<uint16_t>(SwapEndian16(value));
    }
}