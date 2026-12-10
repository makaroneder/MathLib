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

#ifndef MathLib_Interfaces_FunctionT_H
#define MathLib_Interfaces_FunctionT_H
#include "Function.hpp"

namespace MathLib {
    template <typename T, typename Ret, typename... Args>
    struct FunctionT : Function<Ret, Args...> {
        FunctionT(void) {}
        FunctionT(const T& function) : function(function) {}
        [[nodiscard]] T GetFunction(void) const {
            return function;
        }
        [[nodiscard]] virtual Ret Invoke(Args... args) const override {
            return function(args...);
        }

        private:
        T function;
    };
    template <typename Ret, typename... Args, typename T>
    FunctionT<T, Ret, Args...> MakeFunctionT(T function) {
        return FunctionT<T, Ret, Args...>(function);
    }
    template <typename Ret, typename... Args, typename T>
    FunctionT<T, Ret, Args...>* AllocFunctionT(T function) {
        return new FunctionT<T, Ret, Args...>(function);
    }
}

#endif