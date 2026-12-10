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

#ifndef Freestanding
#ifndef MathLib_Libc_HostFunction_H
#define MathLib_Libc_HostFunction_H
#include "../Interfaces/Function.hpp"
#include <functional>

namespace MathLib {
    template <typename Ret, typename... Args>
    struct HostFunction : Function<Ret, Args...> {
        using RawFunction = std::function<Ret(Args...)>;
        HostFunction(void) {}
        HostFunction(RawFunction function) : function(function) {}
        [[nodiscard]] RawFunction GetFunction(void) const {
            return function;
        }
        [[nodiscard]] virtual Ret Invoke(Args... args) const override {
            return function(args...);
        }

        private:
        RawFunction function;
    };
}

#endif
#endif