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

#include "BNFVariable.hpp"

BNFVariable::BNFVariable(void) {}
BNFVariable::BNFVariable(const MathLib::Sequence<char>& name, const BNFValue& value) : value(value), name(MathLib::CollectionToString(name)) {}
bool BNFVariable::CheckName(const MathLib::Sequence<char>& name_) const {
    return name == name_;
}
MathLib::String BNFVariable::GetName(void) const {
    return name;
}
BNFValue BNFVariable::GetValue(void) const {
    return value;
}
bool BNFVariable::Match(const MathLib::Sequence<char>& str, const MathLib::Sequence<BNFVariable>& variables) const {
    return value.Match(str, variables);
}
MathLib::Tree<MathLib::String> BNFVariable::BuildAST(const MathLib::Sequence<char>& str, const MathLib::Sequence<BNFVariable>& variables) const {
    MathLib::Tree<MathLib::String> ret = value.BuildAST(str, variables);
    ret.name = name;
    return ret;
}
size_t BNFVariable::GetDependenceCount(const MathLib::Sequence<char>& variable, const MathLib::Sequence<BNFVariable>& variables) const {
    return value.GetDependenceCount(variable, variables);
}
bool BNFVariable::IsRecursive(const MathLib::Sequence<BNFVariable>& variables) const {
    return value.GetDependenceCount(name, variables);
}
BNFVariable BNFVariable::Substitute(const BNFVariable& variable) const {
    return BNFVariable(name, value.Substitute(variable));
}
BNFVariable BNFVariable::Substitute(const MathLib::Sequence<BNFVariable>& variables) const {
    return BNFVariable(name, value.Substitute(variables));
}
BNFVariable BNFVariable::Simplify(void) const {
    return BNFVariable(name, value.Simplify());
}
size_t BNFVariable::GetDataSize(size_t variableSize) const {
    return value.GetDataSize(variableSize);
}
MathLib::String BNFVariable::ToString(const MathLib::Sequence<char>& padding) const {
    return MathLib::CollectionToString(padding) + '<' + name + "> ::= " + value.ToString();
}
bool BNFVariable::operator==(const BNFVariable& other) const {
    return name == other.name && value == other.value;
}
bool BNFVariable::operator!=(const BNFVariable& other) const {
    return !(*this == other);
}