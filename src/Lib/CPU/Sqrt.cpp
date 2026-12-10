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

#include "Sqrt.hpp"
#include "FPU/FPU.hpp"
#include "../Host.hpp"
#include "FPU/Sqrt.hpp"

namespace MathLib {
    SqrtFunction sqrtFunction = &DefaultSqrt;
    num_t DefaultSqrt(num_t x) {
        #ifdef __x86_64__
        if (waitForFPU) return GenericSqrt(x);
        CheckFPU();
        sqrtFunction = fpu ? &FPUSqrt : &GenericSqrt;
        return sqrtFunction(x);
        #endif
        sqrtFunction = &GenericSqrt;
        return sqrtFunction(x);
    }
    num_t GenericSqrt(num_t x) {
        if (IsNaN(x) || x < 0) return nan;
        if (IsInf(x)) return infinity;
        if (FloatsEqual<num_t>(x, 0)) return 0;
        num_t ret = x;
        num_t prev;
        do {
            prev = ret;
            ret -= (ret * ret - x) / (2 * ret);
        } while (Abs(prev - ret) >= eps);
        return ret;
    }
}