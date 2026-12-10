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

#ifndef MathLib_Interfaces_Printable_H
#define MathLib_Interfaces_Printable_H
#include "Formatter.hpp"

namespace MathLib {
    struct Printable : Allocatable {
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const = 0;
    };
    MakeFormatter(Printable, self, padding, {
        return self.ToString(padding);
    });
    [[nodiscard]] String ToString(const Printable& printable);
    [[nodiscard]] String ToString(const Sequence<char>& string);
    template <typename T>
    String ToString(const Sequence<T>& data) {
        String ret = '{';
        const size_t size = data.GetSize();
        for (size_t i = 0; i < size; i++) ret += Formatter<T>::ToString(data.At(i)) + (((i + 1) == size) ? "" : ", ");
        return ret + '}';
    }
}

#endif