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

#ifndef MathLib_EquationSolver_Node_H
#define MathLib_EquationSolver_Node_H
#include "../Math/Complex.hpp"

namespace MathLib {
    struct Node : Printable {
        enum class Type {
            None,
            Function, Variable, Constant, Array, String, Struct,
            Program,
            Comma,
            Equal, DynamicEqual,
            Add, Sub,
            Mul, Div,
            Pow, Root,
            Factorial,
            Absolute,
            LogicalEqual, LogicalNotEqual,
            LessThan, GreaterThan, LessThanEqual, GreaterThanEqual,
            Index,
            Keyword,
        } type;
        static constexpr const char* keywords[] = {
            "if", "while", "return", "integral", "summation", "product",
            "MakeStruct", "GetField", "SetField",
        };
        String value;
        Node* left;
        Node* right;

        Node(Type type = Type::None, const Sequence<char>& value = ""_M, Node* left = nullptr, Node* right = nullptr);
        virtual ~Node(void) override;
        [[nodiscard]] Node* Recreate(void) const;
        [[nodiscard]] Array<const Node*> ToArray(void) const;
        [[nodiscard]] Array<complex_t> ToNumber(void) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
    };
    [[nodiscard]] Array<const Node*> CommaToArray(const Node* node);
    [[nodiscard]] Node* ArrayToComma(const Sequence<Node*>& array);
    [[nodiscard]] Node* ReplaceVariable(const Node* node, const Sequence<char>& name, const Node* replacement);
    [[nodiscard]] bool ContainsVariable(const Node* node, const Sequence<char>& name);
}

#endif