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

#ifndef MathLib_Compiler_Parser_RewrapperLayer_H
#define MathLib_Compiler_Parser_RewrapperLayer_H
#include "ParserLayer.hpp"

namespace MathLib {
    struct RewrapperParserLayer : ParserLayer {
        RewrapperParserLayer(const ParserNode& base, size_t start, size_t end);
        [[nodiscard]] virtual ParserNode Parse(const Function<ParserNode>& root, const Function<ParserNode>& next, const Sequence<Token>& tokens, size_t& i) const override;

        private:
        ParserNode base;
        size_t start;
        size_t end;
    };
}

#endif