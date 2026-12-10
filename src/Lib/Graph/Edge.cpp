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

#include "Edge.hpp"
#include "../String.hpp"

namespace MathLib {
    Edge::Edge(void) : from(SIZE_MAX), to(SIZE_MAX) {}
    Edge::Edge(size_t from, size_t to) : from(from), to(to) {}
    String Edge::ToString(const Sequence<char>& padding) const {
        return CollectionToString(padding) + Formatter<size_t>::ToString(from) + " -> " + Formatter<size_t>::ToString(to) + ';';
    }
    bool Edge::operator==(const Edge& other) const {
        return from == other.from && to == other.to;
    }
    bool Edge::operator!=(const Edge& other) const {
        return !(*this == other);
    }
}