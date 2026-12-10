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

#include "Vector4.hpp"

namespace MathLib {
    Vector4::Vector4(void) : data { 0, 0, 0, 0 } {}
    Vector4::Vector4(float a, float b, float c, float d) : data { a, b, c, d } {}
    bool Vector4::Equals(const Vector4& other) const {
        for (uint8_t i = 0; i < size; i++)
            if (!MathLib::FloatsEqual<float>(data[i], other.data[i])) return false;
        return true;
    }
    String Vector4::ToString(const Sequence<char>&) const {
        String ret = '['_M;
        for (uint8_t i = 0; i < size; i++) {
            if (i) ret += ", ";
            ret += MathLib::ToString(data[i]);
        }
        return ret + ']';
    }
    Vector4& Vector4::operator+=(const Vector4& other) {
        for (uint8_t i = 0; i < size; i++) data[i] += other.data[i];
        return *this;
    }
    Vector4 Vector4::operator+(const Vector4& other) const {
        Vector4 ret = *this;
        return ret += other;
    }
    Vector4& Vector4::operator-=(const Vector4& other) {
        for (uint8_t i = 0; i < size; i++) data[i] -= other.data[i];
        return *this;
    }
    Vector4 Vector4::operator-(const Vector4& other) const {
        Vector4 ret = *this;
        return ret -= other;
    }
    Vector4& Vector4::operator*=(const float& other) {
        for (uint8_t i = 0; i < size; i++) data[i] *= other;
        return *this;
    }
    Vector4 Vector4::operator*(const float& other) const {
        Vector4 ret = *this;
        return ret *= other;
    }
    Vector4& Vector4::operator/=(const float& other) {
        for (uint8_t i = 0; i < size; i++) data[i] /= other;
        return *this;
    }
    Vector4 Vector4::operator/(const float& other) const {
        Vector4 ret = *this;
        return ret /= other;
    }
    Vector4 Vector4::operator-(int) const {
        return Vector4(-data[0], -data[1], -data[2], -data[3]);
    }
    float Vector4::operator*(const Vector4& other) const {
        float ret = 0;
        for (uint8_t i = 0; i < size; i++) ret += data[i] * other.data[i];
        return ret;
    }
}