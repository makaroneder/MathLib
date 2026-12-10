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

#ifndef MathLib_Interfaces_Comparable_H
#define MathLib_Interfaces_Comparable_H
#include "../Allocator/Allocatable.hpp"

namespace MathLib {
    template <typename Self>
    struct Comparable : Allocatable {
        [[nodiscard]] bool operator==(const Self& other) const {
            return Equals(other);
        }
        [[nodiscard]] bool operator!=(const Self& other) const {
            return !Equals(other);
        }
        [[nodiscard]] virtual bool Equals(const Self& other) const = 0;
    };
}

#endif