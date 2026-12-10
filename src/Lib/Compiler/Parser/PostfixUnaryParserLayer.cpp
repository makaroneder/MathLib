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

#include "PostfixUnaryParserLayer.hpp"

namespace MathLib {
    PostfixUnaryParserLayer::PostfixUnaryParserLayer(size_t nodeType, size_t tokenType) : nodeType(nodeType), tokenType(tokenType) {}
    ParserNode PostfixUnaryParserLayer::Parse(const Function<ParserNode>&, const Function<ParserNode>& next, const Sequence<Token>& tokens, size_t& i) const {
        const ParserNode ret = next();
        if (i >= tokens.GetSize()) return ret;
        const Token token = tokens.AtUnsafe(i);
        if (!token.CheckType(tokenType)) return ret;
        i++;
        return ParserNode(nodeType, token.GetValue(), MakeArray<ParserNode>(ret));
    }
}