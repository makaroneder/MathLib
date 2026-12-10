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

#include "Utils.hpp"
#include "CPU/Ln.hpp"
#include "CPU/Sqrt.hpp"
#include "Math/Trigonometry.hpp"

namespace MathLib {
    void Panic(const Sequence<char>& str) {
        const size_t size = str.GetSize();
        char buff[size + 1];
        for (size_t i = 0; i < size; i++) buff[i] = str.At(i);
        buff[size] = '\0';
        Panic(buff);
    }
    char ToUpper(char chr) {
        return IsLower(chr) ? (chr + 'A' - 'a') : chr;
    }
    char ToLower(char chr) {
        return IsUpper(chr) ? (chr + 'a' - 'A') : chr;
    }
    bool IsUpper(char chr) {
        return IsBetween(chr, 'A', 'Z');
    }
    bool IsLower(char chr) {
        return IsBetween(chr, 'a', 'z');
    }
    bool IsAlpha(char chr) {
        return IsUpper(chr) || IsLower(chr);
    }
    bool IsDigit(char chr) {
        return IsBetween(chr, '0', '9');
    }
    bool IsWhiteSpace(char chr) {
        return chr == ' ' || chr == '\t' || chr == '\n' || chr == '\r';
    }
    void SkipWhiteSpace(const Sequence<char>& str, size_t& i) {
        const size_t size = str.GetSize();
        while (i < size && IsWhiteSpace(str.AtUnsafe(i))) i++;
    }
    bool IsHexDigit(char chr) {
        return IsDigit(chr) || (chr >= 'a' && chr <= 'f') || (chr >= 'A' && chr <= 'F');
    }
    bool IsAlphaDigit(char chr) {
        return IsAlpha(chr) || IsDigit(chr);
    }
    size_t BitwiseAnd(size_t x, size_t y) {
        return x & y;
    }
    size_t BitwiseOr(size_t x, size_t y) {
        return x | y;
    }
    size_t BitwiseXor(size_t x, size_t y) {
        return x ^ y;
    }
    size_t BitwiseNot(size_t x) {
        return ~x;
    }
    size_t BitwiseNand(size_t x, size_t y) {
        return ~(x & y);
    }
    size_t BitwiseNor(size_t x, size_t y) {
        return ~(x | y);
    }
    size_t BitwiseXnor(size_t x, size_t y) {
        return ~(x ^ y);
    }
    uint16_t SwapEndian16(uint16_t x) {
        return (x >> 8) | (x << 8);
    }
    uint32_t SwapEndian32(uint32_t x) {
        return ((x >> 24) & UINT8_MAX <<  0) | ((x >> 8) & UINT8_MAX <<  8) | ((x << 8) & UINT8_MAX << 16) | ((x << 24) & UINT8_MAX << 24);
    }
    uint64_t SwapEndian64(uint64_t x) {
        uint64_t ret = 0;
        uint8_t mult = 7 * 8;
        for (uint8_t i = 0; i < 4; i++) {
            ret |= (x & ((uint64_t)0xff << (i << 3))) << mult;
            mult -= 16;
        }
        for (uint8_t i = 4; i < 8; i++) {
            ret |= (x & ((uint64_t)0xff << (i << 3))) >> mult;
            mult += 16;
        }
        return ret;
    }
    num_t Abs(num_t x) {
        return x < 0 ? -x : x;
    }
    num_t Abs(complex_t x) {
        return x.GetLength();
    }
    num_t Pow(num_t x, num_t y) {
        return Pow(complex_t(x, 0), complex_t(y, 0)).ToReal();
    }
    complex_t Sqrt(complex_t x) {
        return Pow(x, 0.5);
    }
    num_t Sqrt(num_t x) {
        return sqrtFunction(x);
    }
    num_t Cbrt(num_t x) {
        return Pow(x, 1 / 3);
    }
    num_t NaturalLog(num_t x) {
        return lnFunction(x);
    }
    complex_t NaturalLog(complex_t x) {
        return complex_t(NaturalLog(x.GetLength()), x.GetArgument());
    }
    bool IsNaN(num_t x) {
        return x != x;
    }
    bool IsNaN(complex_t x) {
        return IsNaN(x.GetReal()) || IsNaN(x.GetImaginary());
    }
    bool IsInf(num_t x) {
        return x == infinity || x == -infinity;
    }
    bool IsInf(complex_t x) {
        return IsInf(x.GetReal()) || IsInf(x.GetImaginary());
    }
    complex_t Exp(complex_t x) {
        return (complex_t(0, Sin(x.GetImaginary())) + Cos<num_t>(x.GetImaginary())) * Exp(x.GetReal());
    }
    num_t Ceil(num_t x) {
        return Floor(x) + 1;
    }
    num_t Sin(num_t x) {
        return Sin(complex_t(x, 0)).ToReal();
    }
}