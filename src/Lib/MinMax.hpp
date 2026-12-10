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

#ifndef MathLib_MinMax_H
#define MathLib_MinMax_H

namespace MathLib {
    template <typename T>
    [[nodiscard]] constexpr T Max(const T& x, const T& y) {
        return (x < y) ? y : x;
    }
    template <typename T>
    [[nodiscard]] constexpr T Min(const T& x, const T& y) {
        return (x < y) ? x : y;
    }
    template <typename T>
    [[nodiscard]] constexpr T Clamp(const T& x, const T& min, const T& max) {
        if (x < min) return min;
        if (x > max) return max;
        return x;
    }
}

#endif