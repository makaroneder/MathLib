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

#include "UnwrapperParserLayer.hpp"

namespace MathLib {
    UnwrapperParserLayer::UnwrapperParserLayer(size_t start, size_t end) : start(start), end(end) {}
    ParserNode UnwrapperParserLayer::Parse(const Function<ParserNode>& root, const Function<ParserNode>& next, const Sequence<Token>& tokens, size_t& i) const {
        const size_t save = i;
        if (!tokens.At(i).CheckType(start)) return next();
        i++;
        const ParserNode ret = root();
        if (!tokens.At(i).CheckType(end)) {
            i = save;
            return next();
        }
        i++;
        return ret;
    }
}