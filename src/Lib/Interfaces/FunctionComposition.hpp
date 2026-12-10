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

#ifndef MathLib_Interfaces_FunctionComposition_H
#define MathLib_Interfaces_FunctionComposition_H
#include "Function.hpp"

namespace MathLib {
    template <typename Ret, typename Arg1, typename... Args2>
    struct FunctionComposition : Function<Ret, Args2...> {
        FunctionComposition(const Function<Ret, Arg1>& func1, const Function<Arg1, Args2...>& func2) : func1(func1), func2(func2) {}
        [[nodiscard]] virtual Ret Invoke(Args2... args) const override {
            return func1(func2(args...));
        }

        private:
        const Function<Ret, Arg1>& func1;
        const Function<Arg1, Args2...>& func2;
    };
}

#endif