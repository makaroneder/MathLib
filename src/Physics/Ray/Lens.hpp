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

#ifndef Lens_H
#define Lens_H
#include "Refractable.hpp"
#include <Renderer.hpp>

template <typename T>
struct Lens : Refractable<T> {
    Lens(const MathLib::Matrix<T>& position, const T& refractionIndex, const T& radius) : Refractable<T>(position, refractionIndex), radius(radius) {}
    virtual MathLib::Expected<T> GetIntersection(const MathLib::Ray<T>& ray) const override {
        const MathLib::Matrix<T> oc = ray.position - this->position;
        const T a = ray.GetDirection().Dot(ray.GetDirection());
        const T b = oc.Dot(ray.GetDirection()) * 2;
        const T delta = b * b - 4 * a * (oc.Dot(oc) - radius * radius);
        if (delta < 0) return MathLib::Expected<T>();
        const T t1 = (-b - MathLib::Sqrt(delta)) / (a * 2);
        const T t2 = (-b + MathLib::Sqrt(delta)) / (a * 2);
        if (t1 < 0) return t2 < 0 ? MathLib::Expected<T>() : MathLib::Expected<T>(t2);
        else if (t2 < 0) return MathLib::Expected<T>(t1);
        else return MathLib::Expected<T>(MathLib::Min<T>(t1, t2));        
    }
    virtual MathLib::Matrix<T> GetNormal(const MathLib::Matrix<T>& intersection) const override {
        return (intersection - this->position).Normalize();
    }
    void Draw(MathLib::Renderer& renderer, uint32_t color) const {
        renderer.DrawCircle2D<T>(this->position, radius, color);
    }

    private:
    T radius;
};

#endif