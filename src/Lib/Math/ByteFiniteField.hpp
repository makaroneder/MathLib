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

#ifndef MathLib_Math_ByteFiniteField_H
#define MathLib_Math_ByteFiniteField_H
#include "../Interfaces/Printable.hpp"

namespace MathLib {
    struct ByteFiniteField;
    struct ByteFiniteField : Comparable<ByteFiniteField>, Printable {
        uint8_t value;

        ByteFiniteField(void);
        ByteFiniteField(uint8_t value);
        [[nodiscard]] ByteFiniteField XTimes(void) const;
        [[nodiscard]] ByteFiniteField operator+(const ByteFiniteField& other) const;
        ByteFiniteField& operator+=(const ByteFiniteField& other);
        [[nodiscard]] ByteFiniteField operator*(const ByteFiniteField& other) const;
        ByteFiniteField& operator*=(const ByteFiniteField& other);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] virtual bool Equals(const ByteFiniteField& other) const override;
    };
}

#endif