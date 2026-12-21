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

#include "Variable.hpp"
#include "../Math/Constants.hpp"

namespace MathLib {
    Variable::Variable(void) {}
    Variable::Variable(const Sequence<char>& name, const Sequence<char>& dataType, Node* value, bool constant) : name(CollectionToString(name)), dataType(CollectionToString(dataType)), value(value), constant(constant) {}
    Variable::Variable(const Sequence<char>& name, const Sequence<char>& dataType, const Sequence<char>& value, bool constant) : name(CollectionToString(name)), dataType(CollectionToString(dataType)), value(new Node(Node::Type::Constant, value)), constant(constant) {}
    bool Variable::operator==(const Variable& other) const {
        return name == other.name && dataType == other.dataType && constant == other.constant;
    }
    bool Variable::operator!=(const Variable& other) const {
        return !(*this == other);
    }
    Array<Variable> CreateDefaultVariables(void) {
        const Variable defaultVariables[] = {
            Variable("true"_M, "Bool"_M, '1'_M, true),
            Variable("false"_M, "Bool"_M, '0'_M, true),
            Variable("e"_M, "R"_M, ToString(e), true),
            Variable("pi"_M, "R"_M, ToString(pi), true),
        };
        return Array<Variable>(defaultVariables, SizeOfArray(defaultVariables));
    }
}