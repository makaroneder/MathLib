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

#ifndef Term_H
#define Term_H
#include <Interfaces/Printable.hpp>

struct Term;
struct Term : MathLib::Comparable<Term>, MathLib::Printable {
    enum class Type : uint8_t {
        None,
        Variable,
        Comma,
        Assignment,
        TypeDeclaration,
        TypeAbstraction,
        TypeApplication,
        Abstraction,
        Application,
    };
    MathLib::Array<Term> children;
    MathLib::String name;
    Type type;

    Term(void);
    Term(const MathLib::String& name);
    Term(Type type, const MathLib::Array<Term>& children);
    Term(Type type, const Term& a, const Term& b);
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] bool Contains(const Term& term) const;
    [[nodiscard]] Term Replace(const Term& old, const Term& replacement) const;
    [[nodiscard]] virtual bool Equals(const Term& other) const override;

    private:
    [[nodiscard]] MathLib::String ToStringInternal(bool root) const;
};

#endif