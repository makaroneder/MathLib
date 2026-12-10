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

#ifndef MathLib_Compiler_Lexer_StringMatchRule_H
#define MathLib_Compiler_Lexer_StringMatchRule_H
#include "LexerRule.hpp"
#include "../../Typedefs.hpp"

namespace MathLib {
    struct StringMatchLexerRule : LexerRule {
        StringMatchLexerRule(size_t type, const Sequence<char>& value);
        StringMatchLexerRule(size_t type, const Sequence<String>& value);
        virtual void Match(const Sequence<char>& str, size_t& i) const override;

        private:
        Array<String> value;
    };
}

#endif