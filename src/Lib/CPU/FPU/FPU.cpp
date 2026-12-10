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

#ifdef __x86_64__
#include "FPU.hpp"
#include "../CPUID.hpp"

namespace MathLib {
    bool fpu = false;
    bool waitForFPU = false;
    bool checkedFPU = false;

    void CheckFPU(void) {
        if (checkedFPU || waitForFPU) return;
        uintptr_t tmp;
        CPUID(0x1, nullptr, nullptr, nullptr, &tmp);
        fpu = tmp & (1 << (uint8_t)CPUIDBits::D1FPU);
        checkedFPU = true;
    }
}

#endif