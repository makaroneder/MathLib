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

#ifndef MathLib_DynamicalSystem_RosslerSystem_H
#define MathLib_DynamicalSystem_RosslerSystem_H
#include "DynamicalSystem.hpp"
#include "../Math/Vector.hpp"

namespace MathLib {
    template <typename T>
    struct RosslerSystem  : DynamicalSystem<T> {
        RosslerSystem(const Matrix<T>& data, const T& a, const T& b, const T&c) : data(data), a(a), b(b), c(c) {}
        virtual void Update(const T& dt) override {
            const T x = GetX(data);
            const T y = GetY(data);
            const T z = GetZ(data);
            GetX(data) += -(y + z) * dt;
            GetY(data) += (x + a * y) * dt;
            GetZ(data) += (b + z * (x - c)) * dt;
            return data;
        }

        private:
        Matrix<T> data;
        T a;
        T b;
        T c;
    };
}

#endif