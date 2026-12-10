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

#ifndef MathLib_Interfaces_Sequence_Variadic_H
#define MathLib_Interfaces_Sequence_Variadic_H
#include "Sequence.hpp"

namespace MathLib {
    template <typename T>
    [[nodiscard]] T GetVariadicElement(size_t) {
        return T();
    }
    template <typename T, typename... Data>
    [[nodiscard]] T GetVariadicElement(size_t index, T arg, Data... args) {
        return index ? GetVariadicElement<T>(index - 1, args...) : arg;
    }
    template <typename T, T... data>
    struct VariadicSequence : Sequence<T> {
        static constexpr size_t size = sizeof...(data);
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return size;
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return GetVariadicElement<T>(index, data...);
        }
    };
    template <char... data>
    [[nodiscard]] constexpr VariadicSequence<char, data...> operator""_VS(void) {
        return VariadicSequence<char, data...>();
    }
}

#endif