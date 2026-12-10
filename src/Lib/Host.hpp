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

#ifndef MathLib_Host_H
#define MathLib_Host_H
#include "Thread.hpp"
#include "Utils.hpp"

namespace MathLib {
    extern const num_t nan;
    extern const num_t infinity;

    [[noreturn]] void Panic(const char* str);
    [[nodiscard]] size_t GetThreadCount(void);
    [[nodiscard]] Thread* AllocThread(void);
    void DeallocThread(Thread* thread);
    [[nodiscard]] num_t GetTime(void);
    [[nodiscard]] num_t RandomFloat(void);

    [[nodiscard]] num_t StringToNumber(const Sequence<char>& str);
    [[nodiscard]] String ToString(num_t x);
    [[nodiscard]] complex_t Pow(complex_t x, complex_t y);
    [[nodiscard]] num_t Exp(num_t x);
    [[nodiscard]] num_t Round(num_t x);
    [[nodiscard]] num_t Floor(num_t x);
    [[nodiscard]] complex_t Sin(complex_t x);
    [[nodiscard]] num_t InversedTan2(num_t y, num_t x);
}

#endif