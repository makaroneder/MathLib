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

#include "BytePairEncodingSubstitute.hpp"
#include "../../../String.hpp"

namespace MathLib {
    BytePairEncodingSubstitute::BytePairEncodingSubstitute(void) : name(SIZE_MAX), a(SIZE_MAX), b(SIZE_MAX) {}
    BytePairEncodingSubstitute::BytePairEncodingSubstitute(size_t name, size_t a, size_t b) : name(name), a(a), b(b) {}
    bool BytePairEncodingSubstitute::Save(Writable& file) const {
        return file.Write<size_t>(name) && file.Write<size_t>(a) && file.Write<size_t>(b);
    }
    bool BytePairEncodingSubstitute::Load(Readable& file) {
        return file.Read<size_t>(name) && file.Read<size_t>(a) && file.Read<size_t>(b);
    }
    String BytePairEncodingSubstitute::ToString(const Sequence<char>& padding) const {
        return CollectionToString(padding) + Formatter<size_t>::ToString(name) + " = (" + Formatter<size_t>::ToString(a) + ", " + Formatter<size_t>::ToString(b) + ')';
    }
    bool BytePairEncodingSubstitute::operator==(const BytePairEncodingSubstitute& other) const {
        return name == other.name && a == other.a && b == other.b;
    }
    bool BytePairEncodingSubstitute::operator!=(const BytePairEncodingSubstitute& other) const {
        return !(*this == other);
    }
}