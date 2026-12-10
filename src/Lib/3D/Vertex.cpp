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

#include "Vertex.hpp"

namespace MathLib {
    Vertex::Vertex(void) : position(), normal(), texturePosition() {}
    Vertex::Vertex(const Vector3<float>& position, const Vector3<float>& normal, const Vector3<float>& texturePosition) : position(position), normal(normal), texturePosition(texturePosition) {}
    bool Vertex::Equals(const Vertex& other) const {
        return position == other.position && normal == other.normal && texturePosition == other.texturePosition;
    }
}