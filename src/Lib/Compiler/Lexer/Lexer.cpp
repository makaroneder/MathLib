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

#include "Lexer.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    Lexer::Lexer(const Sequence<LexerRule*>& rules) : input(), rules(CollectionToArray<LexerRule*>(rules)), i(0) {}
    Lexer::~Lexer(void) {
        for (LexerRule*& rule : rules) delete rule;
    }
    void Lexer::LoadInput(const Sequence<char>& str) {
        input = CollectionToString(str);
        i = 0;
    }
    Expected<Token> Lexer::LexSingle(void) {
        if (i >= input.GetSize()) return Expected<Token>();
        for (const LexerRule* const& rule : rules) {
            const size_t save = i;
            rule->Match(input, i);
            if (save != i) {
                const size_t type = rule->GetType();
                return Token(type, SubSequence<char>(input, Interval<size_t>(save, i)));
            }
        }
        return Expected<Token>();
    }
    Array<Token> Lexer::Lex(void) {
        const size_t size = input.GetSize();
        Array<Token> ret;
        while (i < size) {
            const Expected<Token> tmp = LexSingle();
            if (!tmp.HasValue() || (!tmp.Get().CheckType(SIZE_MAX) && !ret.Add(tmp.Get()))) return Array<Token>();
        }
        return ret;
    }
}