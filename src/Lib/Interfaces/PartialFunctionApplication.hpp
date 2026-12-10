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

#ifndef MathLib_Interfaces_PartialFunctionApplication_H
#define MathLib_Interfaces_PartialFunctionApplication_H
#include "Function.hpp"

namespace MathLib {
    template <typename Ret, typename T, typename... Args>
    struct PartialFunctionApplication : Function<Ret, Args...> {
        PartialFunctionApplication(const Function<Ret, T, Args...>& function, const T& value) : value(value), function(function) {}
        [[nodiscard]] virtual Ret Invoke(Args... args) const override {
            return function(value, args...);
        }

        private:
        T value;
        const Function<Ret, T, Args...>& function;
    };
}

#endif