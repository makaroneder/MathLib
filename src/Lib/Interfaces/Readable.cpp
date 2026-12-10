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

#include "Readable.hpp"

namespace MathLib {
    bool Readable::ReadBuffer(void* buffer, size_t size) {
        return ReadSizedBuffer(buffer, size) == size;
    }
    Expected<char> Readable::Getc(void) {
        char chr;
        return Read<char>(chr) ? Expected<char>(chr) : Expected<char>();
    }
    String Readable::ReadUntil(char end) {
        String ret;
        while (true) {
            const Expected<char> chr = Getc();
            if (!chr.HasValue() || chr.Get() == end) break;
            ret += chr.Get();
        }
        return ret;
    }
    bool Readable::DefaultSkip(size_t size) {
        if (!size) return true;
        uint8_t buffer[size];
        return ReadBuffer(buffer, size);
    }
}