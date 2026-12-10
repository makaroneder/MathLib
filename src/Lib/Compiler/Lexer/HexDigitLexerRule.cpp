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

#include "HexDigitLexerRule.hpp"
#include "../../Utils.hpp"

namespace MathLib {
    HexDigitLexerRule::HexDigitLexerRule(size_t type) : LexerRule(type) {}
    void HexDigitLexerRule::Match(const Sequence<char>& str, size_t& i) const {
        const size_t size = str.GetSize();
        if (i + 1 >= size) return;
        if (str.AtUnsafe(i) != '0') return;
        if (str.AtUnsafe(i + 1) != 'x') return;
        i += 2;
        while (i < size) {
            const char tmp = str.AtUnsafe(i);
            if (!IsDigit(tmp) && !IsBetween(ToLower(tmp), 'a', 'f')) break;
            i++;
        }
    }
}