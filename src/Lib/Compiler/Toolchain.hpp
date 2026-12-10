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

#ifndef MathLib_Compiler_Toolchain_H
#define MathLib_Compiler_Toolchain_H
#include "Lexer/Lexer.hpp"
#include "Parser/Parser.hpp"

namespace MathLib {
    struct Toolchain : Allocatable {
        Toolchain(Lexer* lexer, Parser* parser, const Function<ParserNode, ParserNode>& optimizer);
        virtual ~Toolchain(void) override;
        void LoadInput(const Sequence<char>& input);
        Array<Token> Lex(const Sequence<char>& input);
        [[nodiscard]] ParserNode GetNode(void) const;
        [[nodiscard]] bool CanParse(void) const;

        private:
        Lexer* lexer;
        Parser* parser;
        const Function<ParserNode, ParserNode>& optimizer;
    };
}

#endif