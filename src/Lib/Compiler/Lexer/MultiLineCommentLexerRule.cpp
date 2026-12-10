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

#include "MultiLineCommentLexerRule.hpp"

namespace MathLib {
    MultiLineCommentLexerRule::MultiLineCommentLexerRule(size_t type) : LexerRule(type) {}
    void MultiLineCommentLexerRule::Match(const Sequence<char>& str, size_t& i) const {
        const size_t size = str.GetSize();
        if (i + 1 >= size) return;
        if (str.AtUnsafe(i) != '/') return;
        if (str.AtUnsafe(i + 1) != '*') return;
        i += 2;
        while (i + 1 < size) {
            if (str.AtUnsafe(i++) != '*' || str.AtUnsafe(i) != '/') continue;
            i++;
            break;
        }
    }
}