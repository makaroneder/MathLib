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
#ifndef MathLib_CPU_CPUID_H
#define MathLib_CPU_CPUID_H
#include <stdint.h>

namespace MathLib {
    enum class CPUIDBits : uint8_t {
        D1FPU = 0,
        D1MSR = 5,
        B7SMEP = 7,
        B7SMAP = 20,
        D1FXSR = 24,
        D1SSE,
        C1XSave,
        C1AVX = 28,
    };
    void CPUID(uintptr_t reg, uintptr_t* a, uintptr_t* b, uintptr_t* c, uintptr_t* d);
}

#endif
#endif