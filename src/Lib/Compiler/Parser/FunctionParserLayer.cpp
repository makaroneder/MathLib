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

#include "FunctionParserLayer.hpp"

namespace MathLib {
    FunctionParserLayer::FunctionParserLayer(size_t nodeType, size_t identifierTokenType, size_t parenthesesTokenType) : nodeType(nodeType), identifierTokenType(identifierTokenType), parenthesesTokenType(parenthesesTokenType) {}
    ParserNode FunctionParserLayer::Parse(const Function<ParserNode>&, const Function<ParserNode>& next, const Sequence<Token>& tokens, size_t& i) const {
        const Token identifier = tokens.At(i);
        if (!identifier.CheckType(identifierTokenType) || !tokens.At(i + 1).CheckType(parenthesesTokenType)) return next();
        ++i;
        return ParserNode(nodeType, identifier.GetValue(), MakeArray<ParserNode>(next()));
    }
}