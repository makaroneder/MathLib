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

#ifndef MathLib_Math_ComplexPosition_H
#define MathLib_Math_ComplexPosition_H
#include "Matrix.hpp"
#include "../Color.hpp"

namespace MathLib {
    template <typename T>
    struct ComplexPosition : Allocatable {
        Complex<T> position;
        Complex<T> value;

        ComplexPosition(void) {}
        ComplexPosition(const Complex<T>& pos, const Complex<T>& val) : position(pos), value(val) {}
        [[nodiscard]] Matrix<T> GetPosition(void) const {
            return CreateVector<T>(position.GetReal(), position.GetImaginary(), 0);
        }
        [[nodiscard]] uint32_t GetColor(void) const {
            return GetRainbow<T>(CreateVector<T>(value.GetReal(), value.GetImaginary(), 0).GetLength());
        }
        [[nodiscard]] bool operator==(const ComplexPosition<T>& other) const {
            return position == other.position && value == other.value;
        }
        [[nodiscard]] bool operator!=(const ComplexPosition<T>& other) const {
            return !(*this == other);
        }
    };
}

#endif