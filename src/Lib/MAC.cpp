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

#include "MAC.hpp"
#include "String.hpp"

namespace MathLib {
    size_t MAC::GetSize(void) const {
        return SizeOfArray(buffer);
    }
    bool MAC::Add(const uint8_t&) {
        return false;
    }
    bool MAC::Reset(void) {
        return false;
    }
    uint8_t* MAC::GetValue(void) {
        return buffer;
    }
    const uint8_t* MAC::GetValue(void) const {
        return buffer;
    }
    bool MAC::Save(Writable& file) const {
        return file.WriteBuffer(buffer, SizeOfArray(buffer));
    }
    bool MAC::Load(Readable& file) {
        return file.ReadBuffer(buffer, SizeOfArray(buffer));
    }
    String MAC::ToString(const Sequence<char>& padding) const {
        String ret = CollectionToString(padding);
        for (uint8_t i = 0; i < SizeOfArray(buffer); i++) {
            if (i) ret += ':';
            ret += MathLib::ToString(buffer[i], 16, 2);
        }
        return ret;
    }
}