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

#ifndef MathLib_3D_STL_Triangle_H
#define MathLib_3D_STL_Triangle_H
#include "STLVector.hpp"
#include "../../Geometry/Triangle.hpp"

namespace MathLib {
    struct STLTriangle {
        STLVector normal;
        STLVector vertices[3];
        uint16_t attributeByteCount;

        STLTriangle(void);
        STLTriangle(const STLVector& a, const STLVector& b, const STLVector& c);
        STLTriangle(const Vector3<float>& a, const Vector3<float>& b, const Vector3<float>& c);
        [[nodiscard]] Triangle<float> ToTriangle(void) const;
    } __attribute__((packed));
}

#endif