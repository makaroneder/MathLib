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

#include "Arch.hpp"
#include <Math/Constants.hpp>
#include <Host.hpp>

MathLib::num_t GenericRealInversedTan(MathLib::num_t x) {
    if (MathLib::Abs(x) > 1) {
        if (x > 0) return MathLib::pi / 2 - GenericRealInversedTan(1 / x);
        else return -MathLib::pi / 2 - GenericRealInversedTan(1 / x);
    }
    else {
        MathLib::num_t result = 0;
        MathLib::num_t term = x;
        const MathLib::num_t tmp = x * x;
        size_t n = 1;
        while (MathLib::Abs(term) > MathLib::eps) {
            result += term;
            term *= -tmp * (2 * n - 1) / (2 * n + 1);
            n++;
        }
        return result;
    }
}
MathLib::num_t GenericInversedTan2(MathLib::num_t y, MathLib::num_t x) {
    if (x > 0) return GenericRealInversedTan(y / x);
    else if (x < 0) {
        if (y >= 0) return GenericRealInversedTan(y / x) + MathLib::pi;
        else return GenericRealInversedTan(y / x) - MathLib::pi;
    }
    else if (y > 0) return MathLib::pi / 2;
    else if (y < 0) return -MathLib::pi / 2;
    else return MathLib::nan;
}
MathLib::num_t GenericExp(MathLib::num_t x) {
    MathLib::num_t sum = 1;
    MathLib::num_t term = 1;
    size_t n = 1;
    while (MathLib::Abs(term) > MathLib::eps) {
        term *= x / n++;
        sum += term;
    }
    return sum;
}