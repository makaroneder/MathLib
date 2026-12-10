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

#ifndef Point_H
#define Point_H
#include <Interfaces/Comparable.hpp>

template <typename T>
struct Point;
template <typename T>
struct Point : MathLib::Comparable<Point<T>> {
    T x;
    T y;

    Point(void) : x(), y() {}
    Point(const T& x, const T& y) : x(x), y(y) {}
    [[nodiscard]] virtual bool Equals(const Point<T>& other) const override {
        return x == other.x && y == other.y;
    }
};

#endif