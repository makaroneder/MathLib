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

#ifndef Vector2_H
#define Vector2_H
#include <Interfaces/Printable.hpp>

struct Vector2 : MathLib::Printable {
    float x;
    float y;

    Vector2(void);
    Vector2(float x, float y);
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] float DotProduct(const Vector2& other) const;
    [[nodiscard]] float GetLengthSquared(void) const;
    [[nodiscard]] float GetLength(void) const;
    [[nodiscard]] Vector2 operator-(void) const;
    [[nodiscard]] Vector2 operator+(const Vector2& other) const;
    [[nodiscard]] Vector2 operator-(const Vector2& other) const;
    [[nodiscard]] Vector2 operator*(const float& scalar) const;
    [[nodiscard]] Vector2 operator/(const float& scalar) const;
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    Vector2& operator*=(const float& scalar);
    Vector2& operator/=(const float& scalar);
};

#endif