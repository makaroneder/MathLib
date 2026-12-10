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

#include "Path.hpp"
#include "../String.hpp"

namespace MathLib {
    Path::Path(void) : vertices() {}
    Path::Path(const Sequence<size_t>& vertices) : vertices(CollectionToArray<size_t>(vertices)) {}
    size_t Path::GetSize(void) const {
        return vertices.GetSize();
    }
    bool Path::Add(const size_t& value) {
        return vertices.Add(value);
    }
    bool Path::Reset(void) {
        return vertices.Reset();
    }
    size_t* Path::GetValue(void) {
        return vertices.GetValue();
    }
    const size_t* Path::GetValue(void) const {
        return vertices.GetValue();
    }
    size_t Path::GetEnd(void) const {
        return vertices.At(vertices.GetSize() - 1);
    }
    Edge Path::GetEdge(void) const {
        return Edge(vertices.At(0), GetEnd());
    }
    bool Path::IsCyclic(void) const {
        return vertices.HasDuplicate();
    }
    String Path::ToString(const Sequence<char>& padding) const {
        const size_t size = vertices.GetSize();
        String ret = CollectionToString(padding);
        for (size_t i = 0; i < size; i++) {
            if (i) ret += " -> ";
            ret += Formatter<size_t>::ToString(vertices.AtUnsafe(i));
        }
        return ret + ';';
    }
}