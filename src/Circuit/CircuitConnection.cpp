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

#include "CircuitConnection.hpp"
#include <String.hpp>

CircuitConnection::CircuitConnection(void) : element(SIZE_MAX), bit(SIZE_MAX) {}
CircuitConnection::CircuitConnection(size_t element, size_t bit) : element(element), bit(bit) {}
MathLib::String CircuitConnection::ToString(const MathLib::Sequence<char>& padding) const {
    return MathLib::CollectionToString(padding) + (element == SIZE_MAX ? "Input" : MathLib::ToString(element, 10)) + '[' + MathLib::ToString(bit, 10) + ']';
}
bool CircuitConnection::operator==(const CircuitConnection& other) const {
    return element == other.element && bit == other.bit;
}
bool CircuitConnection::operator!=(const CircuitConnection& other) const {
    return !(*this == other);
}