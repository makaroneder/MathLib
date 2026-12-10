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

#ifndef MathLib_Interfaces_Derivative_H
#define MathLib_Interfaces_Derivative_H
#include "Interfaces/Function.hpp"

namespace MathLib {
    template <typename Ret, typename Arg>
    Ret GetDerivative(const Function<Ret, Arg>& func, const Arg& x, const Arg& eps) {
        return (func(x + eps) - func(x)) / eps;
    }
    template <typename Ret, typename Arg>
    struct Derivative : Function<Ret, Arg> {
        Derivative(const Function<Ret, Arg>& func, const Arg& eps) : func(func), eps(eps) {}
        [[nodiscard]] virtual Ret Invoke(Arg x) const override {
            return GetDerivative<Ret, Arg>(func, x, eps);
        }

        private:
        const Function<Ret, Arg>& func;
        Arg eps;
    };
}

#endif