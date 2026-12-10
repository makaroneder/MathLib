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

#include "ScopeParserLayer.hpp"
#include "TokenType.hpp"

MathLib::ParserNode ScopeParserLayer::Parse(const MathLib::Function<MathLib::ParserNode>& root, const MathLib::Function<MathLib::ParserNode>& next, const MathLib::Sequence<MathLib::Token>& tokens, size_t& i) const {
    if (!tokens.At(i).CheckType((size_t)TokenType::BracketsStart)) return next();
    i++;
    MathLib::ParserNode ret = MathLib::ParserNode((size_t)TokenType::Scope);
    while (true) {
        if (tokens.At(i).CheckType((size_t)TokenType::BracketsEnd)) break;
        if (!ret.Add(root()) || !tokens.At(i++).CheckType((size_t)TokenType::Semicolon)) return MathLib::ParserNode();
    }
    i++;
    return ret;
}