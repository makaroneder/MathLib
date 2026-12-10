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

#include "ASLIdentifierLexerRule.hpp"
#include <Utils.hpp>

ASLIdentifierLexerRule::ASLIdentifierLexerRule(size_t type) : LexerRule(type) {}
void ASLIdentifierLexerRule::Match(const MathLib::Sequence<char>& str, size_t& i) const {
    const size_t size = str.GetSize();
    if (i >= size) return;
    const size_t save = i;
    bool canBeEmpty = false;
    if (str.AtUnsafe(i) == '\\') {
        canBeEmpty = true;
        i++;
    }
    else if (str.AtUnsafe(i) == '^') {
        i++;
        while (i < size && str.At(i) == '^') i++;
        canBeEmpty = i != save + 1;
    }
    bool first = true;
    if (i >= size && !canBeEmpty) i = save;
    else while (i < size) {
        const char tmp = str.AtUnsafe(i);
        const bool notValidFirst = !MathLib::IsAlpha(tmp) && tmp != '_';
        if (notValidFirst && first) {
            if (canBeEmpty) break;
            i = save;
            return;
        }
        first = canBeEmpty = false;
        if (tmp == '.') first = true;
        else if (notValidFirst && !MathLib::IsDigit(tmp)) break;
        i++;
    }
}