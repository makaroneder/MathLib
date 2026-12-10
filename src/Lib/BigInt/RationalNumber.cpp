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

#include "RationalNumber.hpp"

namespace MathLib {
    NaturalNumber Add(const NaturalNumber& a, const NaturalNumber& b, bool& positive1, bool positive2) {
        if (positive1 == positive2) return a + b;
        if (a > b) return (a - b).Get();
        positive1 = !positive1;
        return (b - a).Get();
    }
    RationalNumber::RationalNumber(void) : a(), b(NaturalNumber::FromT<uint8_t>(1)) {}
    RationalNumber::RationalNumber(Integer nat) : a(nat), b(NaturalNumber::FromT<uint8_t>(1)) {}
    RationalNumber::RationalNumber(Integer a, NaturalNumber b) : a(a), b(b) {}
    RationalNumber RationalNumber::FromFloatingPointString(const Sequence<char>& str) {
        const size_t size = str.GetSize();
        String parsed;
        NaturalNumber div;
        bool start = false;
        bool positive = true;
        const char chr = str.At(start);
        if (chr == '-' || chr == '+') {
            start = true;
            positive = chr == '+';
        }
        for (size_t i = start; i < size; i++) {
            const char chr = str.At(i);
            if (chr == '.') {
                if (!div.IsZero()) return RationalNumber();
                div = NaturalNumber::FromT<uint8_t>(1);
                continue;
            }
            if (!IsDigit(chr)) return RationalNumber();
            parsed += chr;
            div *= NaturalNumber::FromT<uint8_t>(10);
        }
        return RationalNumber(Integer(NaturalNumber(parsed), positive), div.IsZero() ? NaturalNumber::FromT<uint8_t>(1) : div).Simplify();
    }
    size_t RationalNumber::GetSize(void) const {
        return a.GetSize() + b.GetSize();
    }
    RationalNumber RationalNumber::Invert(void) const {
        return RationalNumber(Integer(b, a.positive), a.natural);
    }
    RationalNumber RationalNumber::Simplify(void) const {
        if (a.IsZero()) return RationalNumber();
        const uint8_t primes[] = {
            2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83,
            89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151, 157, 163, 167, 173, 179,
            181, 191, 193, 197, 199, 211, 223, 227, 229, 233, 239, 241, 251,
        };
        RationalNumber ret = *this;
        for (uint8_t i = 0; i < SizeOfArray(primes); i++) {
            uint8_t mod = 0;
            while (true) {
                const Integer tmp1 = ret.a.DivMod(primes[i], mod);
                if (mod) break;
                const NaturalNumber tmp2 = ret.b.DivMod(primes[i], mod);
                if (mod) break;
                ret.a = tmp1;
                ret.b = tmp2;
            }
        }
        return ret;
    }
    bool RationalNumber::Save(Writable& file) const {
        return a.Save(file) && b.Save(file);
    }
    bool RationalNumber::Load(Readable& file) {
        return a.Load(file) && b.Load(file);
    }
    String RationalNumber::ToString(const Sequence<char>& padding) const {
        const String padd = CollectionToString(padding);
        if (b == NaturalNumber::FromT<uint8_t>(1)) return padd + a.ToString();
        return padd + a.ToString() + '/' + b.ToString();
    }
    RationalNumber& RationalNumber::operator+=(const RationalNumber& other) {
        return *this = (*this + other).Simplify();
    }
    RationalNumber RationalNumber::operator+(const RationalNumber& other) const {
        return RationalNumber(a * other.b + other.a * b, b * other.b).Simplify();
    }
    RationalNumber RationalNumber::operator-(void) const {
        return RationalNumber(-a, b);
    }
    RationalNumber& RationalNumber::operator-=(const RationalNumber& other) {
        return *this += -other;
    }
    RationalNumber RationalNumber::operator-(const RationalNumber& other) const {
        return *this + -other;
    }
    RationalNumber& RationalNumber::operator*=(const RationalNumber& other) {
        a *= other.a;
        b *= other.b;
        *this = Simplify();
        return *this;
    }
    RationalNumber RationalNumber::operator*(const RationalNumber& other) const {
        RationalNumber tmp = *this;
        tmp *= other;
        return tmp;
    }
    RationalNumber& RationalNumber::operator/=(const RationalNumber& other) {
        return *this *= other.Invert();
    }
    RationalNumber RationalNumber::operator/(const RationalNumber& other) const {
        return *this * other.Invert();
    }
    RationalNumber& RationalNumber::operator^=(const Integer& other) {
        a ^= other.natural;
        b ^= other.natural;
        if (!other.positive) Swap<NaturalNumber>(a.natural, b);
        return *this = Simplify();
    }
    RationalNumber RationalNumber::operator^(const Integer& other) const {
        RationalNumber tmp = *this;
        tmp ^= other;
        return tmp;
    }
    bool RationalNumber::LessThanEqual(const RationalNumber& other) const {
        return a * other.b <= other.a * b;
    }
}