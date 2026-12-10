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

#ifndef Intersectable_H
#define Intersectable_H
#include <Geometry/Ray.hpp>

template <typename T>
struct Intersectable {
    MathLib::Matrix<T> position;

    Intersectable(const MathLib::Matrix<T>& position) : position(position) {}
    virtual MathLib::Expected<T> GetIntersection(const MathLib::Ray<T>& ray) const = 0;
    virtual MathLib::Ray<T> IntersectionToRay(const MathLib::Matrix<T>& dir, const MathLib::Matrix<T>& intersection, const T& refIndex, bool isInsideLens) const = 0;
};

#endif