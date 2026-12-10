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

#ifndef MathLib_Math_Matrix4x4_H
#define MathLib_Math_Matrix4x4_H
#include "Vector4.hpp"

namespace MathLib {
    struct Matrix4x4 : Printable {
        static constexpr uint8_t width = 4;
        static constexpr uint8_t height = 4;
        static constexpr uint8_t size = width * height;
        float data[size];

        Matrix4x4(void);
        Matrix4x4(const Vector4& row0, const Vector4& row1, const Vector4& row2, const Vector4& row3);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] Matrix4x4 Transpose(void) const;
        [[nodiscard]] float Trace(void) const;
        Matrix4x4& operator+=(const Matrix4x4& other);
        [[nodiscard]] Matrix4x4 operator+(const Matrix4x4& other) const;
        Matrix4x4& operator-=(const Matrix4x4& other);
        [[nodiscard]] Matrix4x4 operator-(const Matrix4x4& other) const;
        Matrix4x4& operator*=(const float& other);
        [[nodiscard]] Matrix4x4 operator*(const float& other) const;
        Matrix4x4& operator/=(const float& other);
        [[nodiscard]] Matrix4x4 operator/(const float& other) const;
        Matrix4x4& operator*=(const Matrix4x4& other);
        [[nodiscard]] Matrix4x4 operator*(const Matrix4x4& other) const;
        [[nodiscard]] Vector4 operator*(const Vector4& other) const;
        [[nodiscard]] Matrix4x4 operator-(int) const;
    };
    [[nodiscard]] Matrix4x4 Scale(float x, float y, float z);
    [[nodiscard]] Matrix4x4 Transalate(float x, float y, float z);
    [[nodiscard]] Matrix4x4 MakePerspectiveMatrix(float fov, float aspectRatio, float near, float far);
    [[nodiscard]] Matrix4x4 RotateX(float angle);
    [[nodiscard]] Matrix4x4 RotateY(float angle);
    [[nodiscard]] Matrix4x4 RotateZ(float angle);
    [[nodiscard]] Matrix4x4 Rotate(float x, float y, float z);
}

#endif