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

#ifndef MathLib_Math_Factorial_H
#define MathLib_Math_Factorial_H
#include "../Host.hpp"

namespace MathLib {
    template <typename T>
    [[nodiscard]] T Gamma(const T& z) {
        T ret = (T)1 / z;
        for (size_t n = 1; true; n++) {
            const T tmp = Pow((T)1 / (T)n + 1, z) / (z / (T)n + 1);
            ret *= tmp;
            if (FloatsEqual<T>(tmp, 1, eps * eps)) break;
        }
        return ret;
    }
    template <typename T>
    [[nodiscard]] T Factorial(const T& z, const T& a) {
        return Pow(a, (z - 1) / a) * Gamma<T>(z / a + 1) / Gamma<T>((T)1 / a + 1);
    }
}

#endif