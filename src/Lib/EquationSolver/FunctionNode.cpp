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

#include "FunctionNode.hpp"

namespace MathLib {
    FunctionNode::FunctionNode(void) {}
    FunctionNode::FunctionNode(const Sequence<char>& name, const Sequence<Variable>& arguments, Node* body, const Sequence<char>& dataType) : name(CollectionToString(name)), arguments(CollectionToArray<Variable>(arguments)), body(body), dataType(CollectionToString(dataType)) {}
    bool FunctionNode::operator==(const FunctionNode& other) const {
        return name == other.name && dataType == other.dataType;
    }
    bool FunctionNode::operator!=(const FunctionNode& other) const {
        return !(*this == other);
    }
}