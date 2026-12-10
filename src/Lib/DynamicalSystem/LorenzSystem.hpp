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

#ifndef MathLib_DynamicalSystem_LorenzSystem_H
#define MathLib_DynamicalSystem_LorenzSystem_H
#include "DynamicalSystem.hpp"
#include "../Math/Vector.hpp"

namespace MathLib {
    template <typename T>
    struct LorenzSystem : DynamicalSystem<T> {
        LorenzSystem(const Matrix<T>& data, const T& s, const T& p, const T& b) : data(data), s(s), p(p), b(b) {}
        virtual Matrix<T> Update(const T& dt) override {
            const T x = GetX(data);
            const T y = GetY(data);
            const T z = GetZ(data);
            GetX(data) += s * (y - x) * dt;
            GetY(data) += (x * (p - z) - y) * dt;
            GetZ(data) += (x * y - b * z) * dt;
            return data;
        }

        private:
        Matrix<T> data;
        T s;
        T p;
        T b;
    };
}

#endif