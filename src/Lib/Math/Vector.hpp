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

#ifndef MathLib_Vector_H
#define MathLib_Vector_H
#include "Matrix.hpp"
#include "../MinMax.hpp"

namespace MathLib {
    enum class VectorAxis {
        X = 0,
        Y,
        Z,
        AxisCount,
    };

    #define GetVectorAxis(vector, axis) (vector).At((size_t)(axis), 0)
    #define GetX(vector) GetVectorAxis(vector, MathLib::VectorAxis::X)
    #define GetY(vector) GetVectorAxis(vector, MathLib::VectorAxis::Y)
    #define GetZ(vector) GetVectorAxis(vector, MathLib::VectorAxis::Z)

    template <typename T>
    [[nodiscard]] Matrix<T> CreateVector(const T& x, const T& y, const T& z) {
        Array<T> arr = Array<T>((size_t)VectorAxis::AxisCount);
        arr.AtUnsafe(0) = x;
        arr.AtUnsafe(1) = y;
        arr.AtUnsafe(2) = z;
        return Matrix<T>(arr.GetSize(), 1, arr);
    }
    template <typename T>
    [[nodiscard]] Matrix<T> ProjectVector(const Matrix<T>& point, const T& fov = 10) {
        if (point.At(point.GetWidth() - 1, 0) <= (1 - fov)) return CreateVector<T>(nan, nan, nan);
        Array<T> arr = Array<T>(point.GetWidth() - 1);
        for (size_t i = 0; i < arr.GetSize(); i++) arr.AtUnsafe(i) = point.AtUnsafe(i, 0);
        return Matrix<T>(point.GetWidth() - 1, 1, arr) / (1 - point.AtUnsafe(point.GetWidth() - 1, 0) / -fov);
    }
    template <typename T>
    [[nodiscard]] Matrix<T> ConvertVectorDimension(const Matrix<T>& point, size_t dimension, const T& fov = 10) {
        if (point.GetWidth() < dimension) return CreateVector<T>(nan, nan, nan);
        Matrix<T> pos = point;
        while (pos.GetWidth() != dimension) pos = ProjectVector<T>(pos, fov);
        return pos;
    }
    template <typename T>
    [[nodiscard]] Matrix<T> Reflect(const Matrix<T>& v, const Matrix<T>& n) {
        return v - n * v.Dot(n) * 2;
    }
    template <typename T>
    [[nodiscard]] Matrix<T> Refract(const Matrix<T>& uv, const Matrix<T>& n, const T& t) {
        const Matrix<T> tmp =  (uv + n * Min<T>((-uv).Dot(n), 1)) * t;
        return tmp + n * -Sqrt(Abs(1 - tmp.GetLengthSquared()));
    }
}

#endif