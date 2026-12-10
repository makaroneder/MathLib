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

#include "Arch/Arch.hpp"
#include "Time.hpp"
#include <Host.hpp>
#include <Logger.hpp>
#include <String.hpp>
#include <Math/Trigonometry.hpp>

[[noreturn]] void ArchPanic(void);
namespace MathLib {
    const num_t nan = __builtin_nanl("");
    const num_t infinity = __builtin_infl();

    num_t GetTime(void) {
        return mainTimer ? mainTimer->GetTime() : 0;
    }
    num_t Exp(num_t x) {
        return ArchExp(x);
    }
    num_t InversedTan2(num_t y, num_t x) {
        return ArchInversedTan2(y, x);
    }
    complex_t ComplexExp(complex_t x) {
        complex_t term = complex_t(1, 0);
        complex_t sum = term;
        size_t n = 1;
        while (term.GetLengthSquared() > eps) {
            term *= complex_t(0, x.GetImaginary()) / n++;
            sum += term;
        }
        return sum * Exp(x.GetReal());
    }
    [[noreturn]] void Panic(const char* str) {
        if (LogString(str)) LogChar('\n');
        ArchPanic();
    }
    num_t StringToNumber(const Sequence<char>& str) {
        size_t i = 0;
        num_t ret = 0;
        while (i < str.GetSize() && str.At(i) != '.') {
            if (!IsDigit(str.At(i))) return nan;
            ret = ret * 10 + (str.At(i++) - '0');
        }
        if (i < str.GetSize() && str.At(i) == '.') {
            i++;
            size_t mult = 10;
            while (i < str.GetSize()) {
                if (!IsDigit(str.At(i))) return nan;
                ret += num_t(str.At(i++) - '0') / mult;
                mult *= 10;
            }
        }
        return ret;
    }
    String ToString(num_t x) {
        bool neg = false;
        if (x < 0) {
            neg = true;
            x *= -1;
        }
        String ret = String(neg ? "-" : "") + ToString((ssize_t)x, 10);
        if ((ssize_t)x == x) return ret;
        ret += '.';
        x -= (ssize_t)x;
        for (size_t i = 0; i < 10; i++) {
            x *= 10;
            ret += '0' + (char)x;
            x -= (ssize_t)x;
        }
        return ret;
    }
    size_t GetThreadCount(void) {
        return 0;
    }
    Thread* AllocThread(void) {
        return nullptr;
    }
    void DeallocThread(Thread* thread) {
        (void)thread;
    }
    uint32_t rand = 1;
    num_t RandomFloat(void) {
        rand = rand * 1103515245 + 12345;
        return (num_t)((rand / (UINT16_MAX + 1)) % ((UINT16_MAX + 1) / 2)) / ((UINT16_MAX + 1) / 2);
    }
    complex_t Pow(complex_t x, complex_t y) {
        return FloatsEqual<num_t>(x.ToReal(), 0) ? complex_t(FloatsEqual<num_t>(y.ToReal(), 0), 0) : ComplexExp(y * NaturalLog(x));
    }
    num_t Round(num_t x) {
        const ssize_t ix = x;
        x -= ix;
        if (Abs(x) >= 0.5) return ix + Sign<num_t>(x);
        else return ix;
    }
    num_t Floor(num_t x) {
        const ssize_t ix = x;
        return x < 0 ? (ix - 1) : ix;
    }
    complex_t Sin(complex_t x) {
        complex_t term = x;
        complex_t sum = term;
        const complex_t tmp = x * x;
        size_t n = 1;
        while (Abs(term) > eps) {
            term *= -tmp / ((2 * n) * (2 * n + 1));
            sum += term;
            n++;
        }
        return sum;
    }
}