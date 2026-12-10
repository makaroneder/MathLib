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

#ifndef MathLib_Math_Vector4_H
#define MathLib_Math_Vector4_H
#include "../Interfaces/Printable.hpp"

namespace MathLib {
    struct Vector4;
    struct Vector4 : Comparable<Vector4>, Printable {
        static constexpr uint8_t size = 4;
        float data[size];

        Vector4(void);
        Vector4(float a, float b, float c, float d);
        [[nodiscard]] virtual bool Equals(const Vector4& other) const override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        Vector4& operator+=(const Vector4& other);
        [[nodiscard]] Vector4 operator+(const Vector4& other) const;
        Vector4& operator-=(const Vector4& other);
        [[nodiscard]] Vector4 operator-(const Vector4& other) const;
        Vector4& operator*=(const float& other);
        [[nodiscard]] Vector4 operator*(const float& other) const;
        Vector4& operator/=(const float& other);
        [[nodiscard]] Vector4 operator/(const float& other) const;
        [[nodiscard]] Vector4 operator-(int) const;
        [[nodiscard]] float operator*(const Vector4& other) const;
    };
}

#endif