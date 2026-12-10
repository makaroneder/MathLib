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

#include "Integer.hpp"

namespace MathLib {
    Integer::Integer(void) : natural(), positive(true) {}
    Integer::Integer(const NaturalNumber& natural) : natural(natural), positive(true) {}
    Integer::Integer(const NaturalNumber& natural, bool positive) : natural(natural), positive(positive) {}
    bool Integer::IsZero(void) const {
        return natural.IsZero();
    }
    bool Integer::IsEven(void) const {
        return natural.IsEven();
    }
    size_t Integer::GetSize(void) const {
        return natural.GetSize();
    }
    String Integer::ToHexString(void) const {
        const String tmp = natural.ToHexString();
        return positive ? tmp : '-'_M + tmp;
    }
    bool Integer::Save(Writable& file) const {
        return natural.Save(file) && file.Write<bool>(positive);
    }
    bool Integer::Load(Readable& file) {
        return natural.Load(file) && file.Read<bool>(positive);
    }
    String Integer::ToString(const Sequence<char>& padding) const {
        String ret = CollectionToString(padding);
        if (!positive) ret += '-';
        return ret + natural.ToString();
    }
    Integer Integer::DivMod(uint8_t other, uint8_t mod) const {
        return Integer(natural.DivMod(other, mod), positive);
    }
    Integer Integer::DivMod(const Integer& other, NaturalNumber& mod) const {
        return Integer(natural.DivMod(other.natural, mod), positive == other.positive);
    }
    Integer Integer::GreatestCommonDivisor(const Integer& other) const {
        return natural.GreatestCommonDivisor(other.natural);
    }
    Integer Integer::LeastCommonMultiple(const Integer& other) const {
        return natural.LeastCommonMultiple(other.natural);
    }
    void Integer::MultiplyBy256(uint8_t last) {
        natural.MultiplyBy256(last);
    }
    Integer Integer::operator+(const Integer& other) const {
        if (positive == other.positive) return Integer(natural + other.natural, positive);
        if (natural > other.natural) return Integer((natural - other.natural).Get(), positive);
        return Integer((other.natural - natural).Get(), !positive);
    }
    Integer& Integer::operator+=(const Integer& other) {
        return *this = *this + other;
    }
    Integer& Integer::operator++(void) {
        if (natural.IsZero()) positive = true;
        if (positive) {
            ++natural;
            return *this;
        }
        --natural;
        return *this;
    }
    Integer Integer::operator++(int) {
        Integer ret = *this;
        ++*this;
        return ret;
    }
    Integer Integer::operator-(void) const {
        return Integer(natural, !positive);
    }
    Integer& Integer::operator-=(const Integer& other) {
        return *this += -other;
    }
    Integer Integer::operator-(const Integer& other) const {
        return *this + -other;
    }
    Integer& Integer::operator--(void) {
        if (natural.IsZero()) positive = false;
        if (positive) {
            --natural;
            return *this;
        }
        ++natural;
        return *this;
    }
    Integer Integer::operator--(int) {
        Integer ret = *this;
        --*this;
        return ret;
    }
    Integer& Integer::operator*=(const Integer& other) {
        natural *= other.natural;
        positive = positive == other.positive;
        return *this;
    }
    Integer Integer::operator*(const Integer& other) const {
        return Integer(natural * other.natural, positive == other.positive);
    }
    Integer& Integer::operator/=(const Integer& other) {
        NaturalNumber mod;
        return *this = DivMod(other, mod);
    }
    Integer Integer::operator/(const Integer& other) const {
        NaturalNumber mod;
        return DivMod(other, mod);
    }
    Integer& Integer::operator%=(const Integer& other) {
        NaturalNumber mod;
        (void)natural.DivMod(other.natural, mod);
        return *this = mod;
    }
    Integer Integer::operator%(const Integer& other) const {
        NaturalNumber mod;
        (void)natural.DivMod(other.natural, mod);
        return mod;
    }
    Integer& Integer::operator^=(const NaturalNumber& other) {
        natural ^= other;
        positive |= other.IsEven();
        return *this;
    }
    Integer Integer::operator^(const NaturalNumber& other) const {
        return Integer(natural ^ other, positive || other.IsEven());
    }
    bool Integer::LessThanEqual(const Integer& other) const {
        if ((IsZero() && other.IsZero()) || (!positive && other.positive)) return true;
        if (positive && other.positive) return natural <= other.natural;
        if (!positive && !other.positive) return other.natural <= natural;
        return false;
    }
}