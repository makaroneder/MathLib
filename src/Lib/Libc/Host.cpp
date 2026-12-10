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
#include "../Host.hpp"
#include "HostThread.hpp"
#include <complex>
#include <time.h>
#ifndef __MINGW32__
#include <thread>
#endif
#define ToStdComplex(x) std::complex<num_t>(x.GetReal(), x.GetImaginary())
#define FromStdComplex(x) complex_t(x.real(), x.imag())

namespace MathLib {
    const num_t nan = NAN;
    const num_t infinity = INFINITY;

    #ifdef __MINGW32__
    size_t GetThreadCount(void) {
        return 0;
    }
    Thread* AllocThread(void) {
        return nullptr;
    }
    void DeallocThread(Thread*) {}
    #else
    size_t threadCount = std::thread::hardware_concurrency();
    size_t GetThreadCount(void) {
        return threadCount;
    }
    Thread* AllocThread(void) {
        if (!threadCount) return nullptr;
        threadCount--;
        return new HostThread();
    }
    void DeallocThread(Thread* thread) {
        threadCount++;
        delete thread;
    }
    #endif
    [[noreturn]] void Panic(const char* str) {
        throw std::runtime_error(str);
    }
    num_t StringToNumber(const Sequence<char>& str) {
        return std::stold(CollectionToString(str).GetValue());
    }
    String ToString(num_t x) {
        const ssize_t ix = (ssize_t)x;
        return (num_t)ix == x ? std::to_string(ix) : std::to_string(x);
    }
    num_t GetTime(void) {
        return (num_t)clock() / CLOCKS_PER_SEC;
    }
    num_t RandomFloat(void) {
        return (num_t)rand() / RAND_MAX;
    }
    complex_t Pow(complex_t x, complex_t y) {
        return FloatsEqual<num_t>(x.ToReal(), 0) ? complex_t(FloatsEqual<num_t>(y.ToReal(), 0), 0) : FromStdComplex(std::pow(ToStdComplex(x), ToStdComplex(y)));
    }
    num_t Exp(num_t x) {
        return std::exp(x);
    }
    num_t Round(num_t x) {
        return std::round(x);
    }
    num_t Floor(num_t x) {
        return std::floor(x);
    }
    complex_t Sin(complex_t x) {
        return FromStdComplex(std::sin(ToStdComplex(x)));
    }
    num_t InversedTan2(num_t y, num_t x) {
        return std::atan2(y, x);
    }
}

#endif