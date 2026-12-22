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

#include "Node.hpp"
#include "TokenType.hpp"

MathLib::String NodeToString(const MathLib::ParserNode& node, const MathLib::String& padding) {
    switch ((TokenType)node.GetType()) {
        case TokenType::Identifier:
        case TokenType::String:
        case TokenType::Number: return node.GetData();
        case TokenType::Instruction: {
            const MathLib::String padd = padding + '\t';
            MathLib::String ret = node.GetData() + '(';
            bool first = true;
            for (const MathLib::ParserNode& child : node) {
                if (!first) ret += ", ";
                ret += NodeToString(child, padd);
                first = false;
            }
            return ret + ')';
        }
        case TokenType::Block: {
            const MathLib::String padd = padding + '\t';
            MathLib::String ret = "{\n";
            for (const MathLib::ParserNode& child : node)
                ret += padd + NodeToString(child, padd) + '\n';
            return ret + padding + '}';
        }
        default: return "";
    }
}