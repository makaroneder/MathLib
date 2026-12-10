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
#include <Interfaces/Dictionary.hpp>

struct Term;
struct Term : MathLib::Comparable<Term> {
    enum class Type : uint8_t {
        None,
        Symbol,
        Variable,
        Abstraction,
        Application,
        Equivalence,
        TypeDeclaration,
        Definition,
    };
    Term* left;
    Term* right;
    size_t value;
    Type type;

    Term(void);
    Term(Type type, size_t value);
    Term(Type type, Term* left, Term* right);
    Term(Type type, size_t value, Term* left, Term* right);
    Term(const Term& other);
    Term(Term&& other);
    ~Term(void);
    Term& operator=(const Term& other);
    Term& operator=(Term&& other);
    [[nodiscard]] virtual bool Equals(const Term& other) const override;
    [[nodiscard]] size_t GetComplexity(void) const;
    [[nodiscard]] Term* Copy(void) const;
    [[nodiscard]] Term* ApplyEquivalence(const Term& other) const;
    [[nodiscard]] Term* Update(const MathLib::Function<Term*, const Term&>& func, bool applyToLeft) const;
    [[nodiscard]] Term* IncrementVariables(size_t inc) const;
};

#endif