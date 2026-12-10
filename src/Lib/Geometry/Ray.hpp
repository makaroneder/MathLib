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

#ifndef MathLib_Geometry_Ray_H
#define MathLib_Geometry_Ray_H
#include "../Math/Quaternion.hpp"
#include "LineShape.hpp"

namespace MathLib {
    template <typename T>
    struct Ray : LineShape<T> {
        Ray(Matrix<T> position, Matrix<T> direction) : LineShape<T>(position), direction(direction.Normalize()) {}
        Ray(Line<T> line) : LineShape<T>(line.start), direction((line.end - line.start).Normalize()) {}
        [[nodiscard]] Matrix<T> At(const T& t) const {
            return this->position + direction * t;
        }
        [[nodiscard]] Matrix<T> GetDirection(void) const {
            return direction;
        }
        [[nodiscard]] virtual bool CollidesWith(const Shape<T>&) const override {
            // TODO:
            return false;
        }
        [[nodiscard]] virtual Array<Line<T>> ToLines(const Matrix<T>& rotation) const override {
            return MakeArray<Line<T>>(Line<T>(this->position, RotateVector<T>(At(1), this->position, rotation)));
        }

        private:
        Matrix<T> direction;
    };
}

#endif