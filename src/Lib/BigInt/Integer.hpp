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

#ifndef MathLib_BigInt_Integer_H
#define MathLib_BigInt_Integer_H
#include "NaturalNumber.hpp"

namespace MathLib {
    struct Integer;
    struct Integer : Orderable<Integer>, Saveable, Printable {
        Integer(void);
        Integer(const NaturalNumber& natural);
        Integer(const NaturalNumber& natural, bool positive);
        [[nodiscard]] bool IsZero(void) const;
        [[nodiscard]] bool IsEven(void) const;
        [[nodiscard]] size_t GetSize(void) const;
        [[nodiscard]] String ToHexString(void) const;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        [[nodiscard]] Integer DivMod(uint8_t other, uint8_t mod) const;
        [[nodiscard]] Integer DivMod(const Integer& other, NaturalNumber& mod) const;
        [[nodiscard]] Integer GreatestCommonDivisor(const Integer& other) const;
        [[nodiscard]] Integer LeastCommonMultiple(const Integer& other) const;
        void MultiplyBy256(uint8_t last);

        Integer& operator+=(const Integer& other);
        [[nodiscard]] Integer operator+(const Integer& other) const;
        Integer& operator++(void);
        Integer operator++(int);

        [[nodiscard]] Integer operator-(void) const;
        Integer& operator-=(const Integer& other);
        [[nodiscard]] Integer operator-(const Integer& other) const;
        Integer& operator--(void);
        Integer operator--(int);

        Integer& operator*=(const Integer& other);
        [[nodiscard]] Integer operator*(const Integer& other) const;

        Integer& operator/=(const Integer& other);
        [[nodiscard]] Integer operator/(const Integer& other) const;
        Integer& operator%=(const Integer& other);
        [[nodiscard]] Integer operator%(const Integer& other) const;

        Integer& operator^=(const NaturalNumber& other);
        [[nodiscard]] Integer operator^(const NaturalNumber& other) const;
        [[nodiscard]] virtual bool LessThanEqual(const Integer& other) const override;

        NaturalNumber natural;
        bool positive;
    };
}

#endif