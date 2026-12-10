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

#ifndef Context_H
#define Context_H
#include "Term.hpp"

struct Context : MathLib::Printable {
    Context(void);
    Context(const MathLib::Array<Term>& theorems);

    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] bool ContainsTheorem(const Term& term) const;
    [[nodiscard]] bool CheckTypeEqualityWithReplacements(const Term& type1, const Term& type2, const Term& rep1, const Term& rep2, const Context& ignoredTheorems, bool check) const;
    [[nodiscard]] bool AreTypesEqualInternal(const Term& type1, const Term& type2, const Context& ignoredTheorems) const;
    [[nodiscard]] bool AreTypesEqual(const Term& type1, const Term& type2) const;
    [[nodiscard]] Term GetTrivialTypeOf(const Term& term) const;
    [[nodiscard]] Term GetTypeOf(const Term& term) const;
    [[nodiscard]] bool CanBeTypeOf(const Term& term, const Term& type) const;
    [[nodiscard]] Term RunSingle(const Term& term, bool runVariables) const;
    [[nodiscard]] Term Run(const Term& term, size_t depth, bool runVariables) const;
    [[nodiscard]] bool AreComputationallyEqual(const Term& term1, const Term& term2) const;
    [[nodiscard]] bool TypeCheck(const Term& term);

    private:
    Context(const MathLib::Array<Term>& theorems, const Context* const parent);
    [[nodiscard]] MathLib::String ToStringInternal(const MathLib::String& padding) const;
    [[nodiscard]] Context AppendTypeDeclaration(const Term& term) const;

    MathLib::Array<Term> theorems;
    const Context* const parent;
};

#endif