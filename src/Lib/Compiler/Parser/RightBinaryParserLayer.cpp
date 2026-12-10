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

#include "RightBinaryParserLayer.hpp"

namespace MathLib {
    RightBinaryParserLayer::RightBinaryParserLayer(size_t nodeType, size_t tokenType) : nodeType(nodeType), tokenType(tokenType) {}
    ParserNode RightBinaryParserLayer::Parse(const Function<ParserNode>&, const Function<ParserNode>& next, const Sequence<Token>& tokens, size_t& i) const {
        const size_t size = tokens.GetSize();
        ParserNode ret = next();
        ParserNode* curr = &ret;
        while (i < size) {
            const Token token = tokens.AtUnsafe(i);
            if (!token.CheckType(tokenType)) break;
            i++;
            *curr = ParserNode(nodeType, token.GetValue(), MakeArray<ParserNode>(*curr, next()));
            curr = &curr->AtUnsafe(1);
        }
        return ret;
    }
}