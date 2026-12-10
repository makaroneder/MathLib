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

#include "StringMatchLexerRule.hpp"

namespace MathLib {
    StringMatchLexerRule::StringMatchLexerRule(size_t type, const Sequence<char>& value) : LexerRule(type), value(MakeArray<String>(CollectionToString(value))) {}
    StringMatchLexerRule::StringMatchLexerRule(size_t type, const Sequence<String>& value) : LexerRule(type), value(CollectionToArray<String>(value)) {}
    void StringMatchLexerRule::Match(const Sequence<char>& str, size_t& i) const {
        for (const Sequence<char>& pattern : value) {
            const size_t size = pattern.GetSize();
            if (str.GetSize() < i + size) continue;
            bool match = true;
            for (size_t j = 0; j < size; j++) {
                if (str.At(i + j) != pattern.At(j)) {
                    match = false;
                    break;
                }
            }
            if (match) i += size;
        }
    }
}