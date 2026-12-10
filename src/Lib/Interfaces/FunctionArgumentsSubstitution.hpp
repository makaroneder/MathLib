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

#ifndef MathLib_Interfaces_FunctionArgumentsSubstitution_H
#define MathLib_Interfaces_FunctionArgumentsSubstitution_H
#include "Sequence/SequenceSubstitution.hpp"

namespace MathLib {
    template <typename Ret, typename Arg>
    struct FunctionArgumentsSubstitution : Function<Ret, Arg> {
        FunctionArgumentsSubstitution(const Function<Ret, const Sequence<Arg>&>& func, const Sequence<Arg>& args, size_t index) : func(func), args(args), index(index) {}
        [[nodiscard]] virtual Ret Invoke(const Arg arg) const override {
            return func(SequenceSubstitution<Arg>(args, arg, index));
        }

        private:
        const Function<Ret, const Sequence<Arg>&>& func;
        const Sequence<Arg>& args;
        size_t index;
    };
}

#endif