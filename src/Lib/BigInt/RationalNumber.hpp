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

#ifndef MathLib_BigInt_RationalNumber_H
#define MathLib_BigInt_RationalNumber_H
#include "Integer.hpp"

namespace MathLib {
    struct RationalNumber;
    struct RationalNumber : Orderable<RationalNumber>, Saveable, Printable {
        RationalNumber(void);
        RationalNumber(Integer nat);
        RationalNumber(Integer a, NaturalNumber b);
        [[nodiscard]] static RationalNumber FromFloatingPointString(const Sequence<char>& str);
        [[nodiscard]] size_t GetSize(void) const;
        [[nodiscard]] RationalNumber Invert(void) const;
        [[nodiscard]] RationalNumber Simplify(void) const;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        RationalNumber& operator+=(const RationalNumber& other);
        [[nodiscard]] RationalNumber operator+(const RationalNumber& other) const;
        [[nodiscard]] RationalNumber operator-(void) const;
        RationalNumber& operator-=(const RationalNumber& other);
        [[nodiscard]] RationalNumber operator-(const RationalNumber& other) const;
        RationalNumber& operator*=(const RationalNumber& other);
        [[nodiscard]] RationalNumber operator*(const RationalNumber& other) const;
        RationalNumber& operator/=(const RationalNumber& other);
        [[nodiscard]] RationalNumber operator/(const RationalNumber& other) const;
        RationalNumber& operator^=(const Integer& other);
        [[nodiscard]] RationalNumber operator^(const Integer& other) const;
        [[nodiscard]] virtual bool LessThanEqual(const RationalNumber& other) const override;

        private:
        Integer a;
        NaturalNumber b;
    };
}

#endif