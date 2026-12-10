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

#include "Formula.hpp"

Formula::Formula(void) : value(), children(), type(Type::None) {}
Formula::Formula(const MathLib::Sequence<char>& value) : value(MathLib::CollectionToString(value)), children(), type(Type::Variable) {}
Formula::Formula(Type type, const MathLib::Sequence<Formula>& children) : value(), children(MathLib::CollectionToArray<Formula>(children)), type(type) {}
MathLib::String Formula::ToString(const MathLib::Sequence<char>& padding) const {
    return MathLib::CollectionToString(padding) + ToStringInternal(true);
}
bool Formula::Equals(const Formula& other) const {
    return type == other.type && value == other.value && children == other.children;
}
MathLib::String Formula::ToStringInternal(bool root) const {
    switch (type) {
        case Type::Variable: return value;
        case Type::Conjunction: {
            const MathLib::String ret = children.At(0).ToStringInternal(false) + " && " + children.At(1).ToStringInternal(false);
            return root ? ret : ('('_M + ret + ')');
        }
        case Type::Disjunction: {
            const MathLib::String ret = children.At(0).ToStringInternal(false) + " || " + children.At(1).ToStringInternal(false);
            return root ? ret : ('('_M + ret + ')');
        }
        case Type::Implication: {
            const MathLib::String ret = children.At(0).ToStringInternal(false) + " -> " + children.At(1).ToStringInternal(false);
            return root ? ret : ('('_M + ret + ')');
        }
        case Type::Negation: return '!'_M + children.At(0).ToStringInternal(false);
        default: return "";
    }
}