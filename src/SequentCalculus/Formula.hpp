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

#ifndef Formula_H
#define Formula_H
#include <Interfaces/Printable.hpp>

struct Formula;
struct Formula : MathLib::Comparable<Formula>, MathLib::Printable {
    enum class Type : uint8_t {
        None,
        Variable,
        Conjunction,
        Disjunction,
        Implication,
        Negation,
    };
    MathLib::String value;
    MathLib::Array<Formula> children;
    Type type;

    Formula(void);
    Formula(const MathLib::Sequence<char>& value);
    Formula(Type type, const MathLib::Sequence<Formula>& children);
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] virtual bool Equals(const Formula& other) const override;

    private:
    [[nodiscard]] MathLib::String ToStringInternal(bool root) const;
};

#endif