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

#include "STLVector.hpp"

namespace MathLib {
    STLVector::STLVector(void) : x(0), y(0), z(0) {}
    STLVector::STLVector(float x, float y, float z) : x(x), y(y), z(z) {}
    STLVector::STLVector(const Vector3<float>& vector) : x(vector.x), y(vector.y), z(vector.z) {}
    Vector3<float> STLVector::ToVector3(void) const {
        return Vector3<float>(x, y, z);
    }
}