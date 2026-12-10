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

#include "Vector2.hpp"

Vector2::Vector2(void) : x(0), y(0) {}
Vector2::Vector2(float x, float y) : x(x), y(y) {}
MathLib::String Vector2::ToString(const MathLib::Sequence<char>& padding) const {
    return MathLib::CollectionToString(padding) + '[' + MathLib::ToString(x) + ", " + MathLib::ToString(y) + ']';
}
float Vector2::DotProduct(const Vector2& other) const {
    return x * other.x + y * other.y;
}
float Vector2::GetLengthSquared(void) const {
    return x * x + y * y;
}
float Vector2::GetLength(void) const {
    return MathLib::Sqrt(GetLengthSquared());
}
Vector2 Vector2::operator-(void) const {
    return Vector2(-x, -y);
}
Vector2 Vector2::operator+(const Vector2& other) const {
    return Vector2(x + other.x, y + other.y);
}
Vector2 Vector2::operator-(const Vector2& other) const {
    return Vector2(x - other.x, y - other.y);
}
Vector2 Vector2::operator*(const float& scalar) const {
    return Vector2(x * scalar, y * scalar);
}
Vector2 Vector2::operator/(const float& scalar) const {
    return Vector2(x / scalar, y / scalar);
}
Vector2& Vector2::operator+=(const Vector2& other) {
    x += other.x;
    y += other.y;
    return *this;
}
Vector2& Vector2::operator-=(const Vector2& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}
Vector2& Vector2::operator*=(const float& scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}
Vector2& Vector2::operator/=(const float& scalar) {
    x /= scalar;
    y /= scalar;
    return *this;
}