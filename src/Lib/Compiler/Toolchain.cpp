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

#include "Toolchain.hpp"

namespace MathLib {
    Toolchain::Toolchain(Lexer* lexer, Parser* parser, const Function<ParserNode, ParserNode>& optimizer) : lexer(lexer), parser(parser), optimizer(optimizer) {}
    Toolchain::~Toolchain(void) {
        delete lexer;
        delete parser;
    }
    void Toolchain::LoadInput(const Sequence<char>& input) {
        parser->LoadInput(Lex(input));
    }
    Array<Token> Toolchain::Lex(const Sequence<char>& input) {
        lexer->LoadInput(input);
        return lexer->Lex();
    }
    ParserNode Toolchain::GetNode(void) const {
        return optimizer(parser->Parse());
    }
    bool Toolchain::CanParse(void) const {
        return parser->CanParse();
    }
}