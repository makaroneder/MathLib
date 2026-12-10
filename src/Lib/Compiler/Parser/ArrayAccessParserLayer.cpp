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

#include "ArrayAccessParserLayer.hpp"

namespace MathLib {
    ArrayAccessParserLayer::ArrayAccessParserLayer(size_t type, size_t start, size_t end) : type(type), start(start), end(end) {}
    ParserNode ArrayAccessParserLayer::Parse(const Function<ParserNode>&, const Function<ParserNode>& next, const Sequence<Token>& tokens, size_t& i) const {
        const ParserNode ret = next();
        if (i >= tokens.GetSize() || !tokens.At(i).CheckType(start)) return ret;
        i++;
        const ParserNode index = next();
        if (!tokens.At(i++).CheckType(end)) return ParserNode();
        return ParserNode(type, ""_M, MakeArray<ParserNode>(ret, index));
    }
}