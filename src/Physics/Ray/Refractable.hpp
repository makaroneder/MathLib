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

#ifndef Refractable_H
#define Refractable_H
#include "Intersectable.hpp"

template <typename T>
MathLib::Matrix<T> Refract(const MathLib::Matrix<T>& direction, const MathLib::Matrix<T>& normal, T n1, T n2) {
    const T n = n1 / n2;
    const T cosI = -normal.Dot(direction);
    const T sinT2 = n * n * (1 - cosI * cosI);
    if (sinT2 > 1) return MathLib::CreateVector<T>(0, 0, 0);
    return direction * n + normal * (n * cosI - MathLib::Sqrt(1 - sinT2));
}
template <typename T>
struct Refractable : Intersectable<T> {
    Refractable(const MathLib::Matrix<T>& position, const T& refractionIndex) : Intersectable<T>(position), refractionIndex(refractionIndex) {}
    virtual MathLib::Matrix<T> GetNormal(const MathLib::Matrix<T>& intersection) const = 0;
    virtual MathLib::Ray<T> IntersectionToRay(const MathLib::Matrix<T>& dir, const MathLib::Matrix<T>& intersection, const T& refIndex, bool isInsideLens) const override {
        const MathLib::Matrix<T> normal = GetNormal(intersection);
        T n1 = refIndex;
        T n2 = refractionIndex;
        if (isInsideLens) MathLib::Swap<T>(n1, n2);
        return MathLib::Ray<T>(intersection, Refract<T>(dir, isInsideLens ? -normal : normal, n1, n2).Normalize());
    }

    private:
    T refractionIndex;
};

#endif