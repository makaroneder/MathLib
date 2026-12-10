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

#include "STLTriangle.hpp"

namespace MathLib {
    STLTriangle::STLTriangle(void) : normal(), attributeByteCount(0) {}
    STLTriangle::STLTriangle(const STLVector& a, const STLVector& b, const STLVector& c) : normal(), vertices { a, b, c, }, attributeByteCount(0) {
        normal = ToTriangle().GetNormal();
    }
    STLTriangle::STLTriangle(const Vector3<float>& a, const Vector3<float>& b, const Vector3<float>& c) : STLTriangle(STLVector(a), STLVector(b), STLVector(c)) {}
    Triangle<float> STLTriangle::ToTriangle(void) const {
        return Triangle<float>(vertices[0].ToVector3(), vertices[1].ToVector3(), vertices[2].ToVector3());
    }
}