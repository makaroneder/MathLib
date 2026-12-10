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

#ifndef LambdaTerm_H
#define LambdaTerm_H
#include <Interfaces/Printable.hpp>

struct LambdaTerm;
struct LambdaTerm : MathLib::Comparable<LambdaTerm>, MathLib::Printable {
    enum class Type : uint8_t {
        None,
        Variable,
        Abstraction,
        Application,
        Binding,
        String,
        Pattern,
    };
    MathLib::String value;
    MathLib::Array<LambdaTerm> children;
    Type type;

    LambdaTerm(void);
    LambdaTerm(const MathLib::Sequence<char>& value, bool string);
    LambdaTerm(const LambdaTerm& func, const LambdaTerm& arg);
    LambdaTerm(const LambdaTerm& func, const MathLib::Sequence<char>& arg);
    LambdaTerm(const MathLib::Sequence<char>& name, const LambdaTerm& value);
    LambdaTerm(const MathLib::Sequence<LambdaTerm>& cases);
    [[nodiscard]] bool Match(const LambdaTerm& term, MathLib::WritableSequence<LambdaTerm>& bindings) const;
    [[nodiscard]] LambdaTerm Run(const MathLib::Sequence<LambdaTerm>& bindings) const;
    [[nodiscard]] MathLib::Array<MathLib::String> GetVariables(void) const;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] virtual bool Equals(const LambdaTerm& other) const override;

    private:
    [[nodiscard]] MathLib::String ToStringInternal(bool root) const;
};

#endif