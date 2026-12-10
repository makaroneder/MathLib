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

#ifndef MathLib_ArgMinMax_H
#define MathLib_ArgMinMax_H
#include "ArgMinMaxData.hpp"

namespace MathLib {
    template <typename Ret, typename Arg>
    ArgMinMaxData<Ret, Arg> ArgMinMax(const Sequence<Arg>& sequence, const Function<Ret, Arg>& func, bool max) {
        Ret ret = max ? -infinity : infinity;
        Array<Arg> args;
        const size_t size = sequence.GetSize();
        for (size_t i = 0; i < size; i++) {
            const Arg arg = sequence.At(i);
            const Ret tmp = func(arg);
            if (FloatsEqual<Ret>(ret, tmp)) {
                if (!args.Add(arg)) return (ArgMinMaxData<Ret, Arg>());
            }
            else if ((ret < tmp) == max) {
                ret = tmp;
                args = MakeArray<Arg>(arg);
            }
        }
        return (ArgMinMaxData<Ret, Arg>(ret, args));
    }
}

#endif