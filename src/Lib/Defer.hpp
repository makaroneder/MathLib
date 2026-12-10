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

#ifndef MathLib_Defer_H
#define MathLib_Defer_H
#include "Interfaces/FunctionT.hpp"

namespace MathLib {
    struct Defer : Allocatable {
        Defer(const Function<void>* function);
        virtual ~Defer(void) override;

        private:
        const Function<void>* function;
    };
    #define defer1(x, y) x##y
    #define defer2(x, y) defer1(x, y)
    #define defer3(x) defer2(x, __COUNTER__)
    #define defer(code) const MathLib::Defer defer3(_defer) = MathLib::AllocFunctionT<void>([&](void){ code; })
}

#endif