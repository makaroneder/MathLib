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

#ifndef MathLib_Geometry_LineShape_H
#define MathLib_Geometry_LineShape_H
#include "Shape.hpp"
#include "Line.hpp"

namespace MathLib {
    template <typename T>
    struct LineShape : Shape<T> {
        LineShape(const Matrix<T>& pos) : Shape<T>(pos) {}
        [[nodiscard]] virtual Array<Line<T>> ToLines(const Matrix<T>& rotation) const = 0;
    };
}

#endif