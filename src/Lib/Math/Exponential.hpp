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

#ifndef MathLib_Math_Exponential_H
#define MathLib_Math_Exponential_H
#include "../Expected.hpp"

#define CreateExponential(self, req, identity)                      \
[[nodiscard]] MathLib::Expected<self> UnsignedPow(size_t n) const { \
    if (!(req)) return MathLib::Expected<self>();                   \
    if (!n) return identity;                                        \
    self ret = *this;                                               \
    for (size_t i = 1; i < n; i++) ret *= *this;                    \
    return MathLib::Expected<self>(ret);                            \
}

#endif