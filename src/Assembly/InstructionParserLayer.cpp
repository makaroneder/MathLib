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

#include "InstructionParserLayer.hpp"
#include "TokenType.hpp"

MathLib::ParserNode InstructionParserLayer::Parse(const MathLib::Function<MathLib::ParserNode>& root, const MathLib::Function<MathLib::ParserNode>& next, const MathLib::Sequence<MathLib::Token>& tokens, size_t& i) const {
    const MathLib::Token identifier = tokens.AtUnsafe(i);
    if (!identifier.CheckType((size_t)TokenType::Identifier)) return next();
    const size_t size = tokens.GetSize();
    if (i + 1 >= size || !tokens.AtUnsafe(i + 1).CheckType((size_t)TokenType::ParenthesesStart)) return next();
    i += 2;
    MathLib::Array<MathLib::ParserNode> args;
    while (i < size && !tokens.AtUnsafe(i).CheckType((size_t)TokenType::ParenthesesEnd)) {
        if (args.GetSize() && !tokens.AtUnsafe(i++).CheckType((size_t)TokenType::Comma)) return MathLib::ParserNode();
        if (!args.Add(root())) return MathLib::ParserNode();
    }
    if (++i > size) return MathLib::ParserNode();
    return MathLib::ParserNode((size_t)TokenType::Instruction, identifier.GetValue(), args);
}