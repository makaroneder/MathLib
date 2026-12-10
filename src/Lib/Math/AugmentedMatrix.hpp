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

#ifndef MathLib_Math_AugmentedMatrix_H
#define MathLib_Math_AugmentedMatrix_H
#include "../SingleTypePair.hpp"
#include "Matrix.hpp"

namespace MathLib {
    template <typename T>
    struct AugmentedMatrix : Matrix<T> {
        AugmentedMatrix(size_t width, size_t height, size_t secondStart) : Matrix<T>(width, height), secondStart(secondStart) {}
        AugmentedMatrix(size_t width, size_t height, const Sequence<T>& data, size_t secondStart) : Matrix<T>(width, height, data), secondStart(secondStart) {}
        AugmentedMatrix(const Matrix<T>& a, const Matrix<T>& b) : Matrix<T>(a.GetWidth() + b.GetWidth(), a.GetHeight()), secondStart(a.GetWidth()) {
            for (size_t y = 0; y < a.GetHeight(); y++) {
                for (size_t x = 0; x < a.GetWidth(); x++) this->AtUnsafe(x, y) = a.AtUnsafe(x, y);
                for (size_t x = 0; x < b.GetWidth(); x++) this->AtUnsafe(x + a.GetWidth(), y) = b.AtUnsafe(x, y);
            }
        }
        AugmentedMatrix(const Matrix<T>& data, size_t secondStart) : Matrix<T>(data), secondStart(secondStart) {}
        [[nodiscard]] size_t GetSecondOffset(void) const {
            return secondStart;
        }
        [[nodiscard]] Expected<SingleTypePair<Matrix<T>>> GetMatrix(void) const {
            Matrix<T> a = Matrix<T>(secondStart, this->GetHeight());
            Matrix<T> b = Matrix<T>(this->GetWidth() - secondStart, this->GetHeight());
            const Interval<size_t> y = Interval<size_t>(0, a.GetHeight());
            if (!a.Insert(*this, Interval<size_t>(0, a.GetWidth()), y, Interval<size_t>(0, a.GetWidth()), y)) return Expected<SingleTypePair<Matrix<T>>>();
            if (!b.Insert(*this, Interval<size_t>(0, b.GetWidth()), y, Interval<size_t>(a.GetWidth(), a.GetWidth() + b.GetWidth()), y)) return Expected<SingleTypePair<Matrix<T>>>();
            return SingleTypePair<Matrix<T>>(a, b);
        }

        private:
        size_t secondStart;
    };
}

#endif