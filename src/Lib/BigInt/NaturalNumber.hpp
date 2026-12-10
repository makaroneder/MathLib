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

#ifndef MathLib_BigInt_NaturalNumber_H
#define MathLib_BigInt_NaturalNumber_H
#include "../Expected.hpp"
#include "../SingleTypePair.hpp"
#include "../Interfaces/Saveable.hpp"
#include "../Interfaces/Printable.hpp"
#include "../Interfaces/Orderable.hpp"

namespace MathLib {
    struct NaturalNumber;
    struct NaturalNumber : Orderable<NaturalNumber>, Saveable, Printable {
        Array<uint8_t> data;

        NaturalNumber(void);
        NaturalNumber(size_t size);
        NaturalNumber(const Sequence<uint8_t>& data);
        NaturalNumber(const Sequence<char>& str);
        template <typename T>
        static NaturalNumber FromT(const T& number) {
            NaturalNumber ret;
            ret.data = Array<uint8_t>((const uint8_t*)&number, sizeof(T));
            return ret;
        }
        [[nodiscard]] bool IsZero(void) const;
        [[nodiscard]] bool IsEven(void) const;
        [[nodiscard]] size_t GetDegree(void) const;
        [[nodiscard]] size_t GetSize(void) const;
        [[nodiscard]] bool GetBit(size_t n) const;
        [[nodiscard]] String ToHexString(void) const;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] NaturalNumber RandomLessThanEqual(void) const;
        [[nodiscard]] NaturalNumber Add(const Sequence<uint8_t>& other, uint8_t carry) const;
        [[nodiscard]] NaturalNumber DivMod(const uint8_t& other, uint8_t& mod) const;
        [[nodiscard]] NaturalNumber DivMod(const NaturalNumber& other, NaturalNumber& mod) const;
        [[nodiscard]] NaturalNumber Mul(const NaturalNumber& other) const;
        [[nodiscard]] NaturalNumber DivModBySubtraction(const NaturalNumber& other, NaturalNumber& mod) const;
        [[nodiscard]] NaturalNumber LongDivMod(const NaturalNumber& other, NaturalNumber& mod) const;
        [[nodiscard]] NaturalNumber Factorial(const NaturalNumber& level) const;
        [[nodiscard]] NaturalNumber GreatestCommonDivisor(const NaturalNumber& other) const;
        [[nodiscard]] NaturalNumber LeastCommonMultiple(const NaturalNumber& other) const;
        [[nodiscard]] NaturalNumber GenerateCoprime(void) const;
        [[nodiscard]] NaturalNumber GetModularInverse(const NaturalNumber& mod) const;
        [[nodiscard]] NaturalNumber GetModularInverseByFermatsLittleTheorem(const NaturalNumber& mod) const;
        [[nodiscard]] NaturalNumber ModularExponentiation(const NaturalNumber& exp, const NaturalNumber& mod) const;
        void MultiplyBy256(uint8_t last);
        void MultiplyBy256ToThePowerOf(size_t n);

        NaturalNumber& operator+=(const Sequence<uint8_t>& other);
        [[nodiscard]] NaturalNumber operator+(const Sequence<uint8_t>& other) const;
        NaturalNumber& operator+=(const NaturalNumber& other);
        [[nodiscard]] NaturalNumber operator+(const NaturalNumber& other) const;
        NaturalNumber& operator++(void);
        NaturalNumber operator++(int);

        [[nodiscard]] Expected<NaturalNumber> operator-(const NaturalNumber& other) const;
        NaturalNumber& operator-=(const NaturalNumber& other);
        NaturalNumber& operator--(void);
        NaturalNumber operator--(int);

        NaturalNumber& operator*=(const NaturalNumber& other);
        [[nodiscard]] NaturalNumber operator*(const NaturalNumber& other) const;

        NaturalNumber& operator/=(const NaturalNumber& other);
        [[nodiscard]] NaturalNumber operator/(const NaturalNumber& other) const;
        NaturalNumber& operator%=(const NaturalNumber& other);
        [[nodiscard]] NaturalNumber operator%(const NaturalNumber& other) const;

        NaturalNumber& operator^=(const NaturalNumber& other);
        [[nodiscard]] NaturalNumber operator^(const NaturalNumber& other) const;
        [[nodiscard]] virtual bool LessThanEqual(const NaturalNumber& other) const override;

        private:
        [[nodiscard]] uint8_t At(size_t i) const;
    };
}

#endif