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

#include "Token.hpp"
#include "../../String.hpp"

namespace MathLib {
    Token::Token(void) : value(), type(SIZE_MAX) {}
    Token::Token(size_t type, const Sequence<char>& value) : value(CollectionToString(value)), type(type) {}
    bool Token::CheckType(size_t t) const {
        return type == t;
    }
    String Token::GetValue(void) const {
        return value;
    }
    String Token::ToString(const Sequence<char>& padding) const {
        return CollectionToString(padding) + (type == SIZE_MAX ? "Invalid token" : Formatter<size_t>::ToString(type) + (value.IsEmpty() ? "" : ": "_M + value));
    }
    bool Token::operator==(const Token& other) const {
        return type == other.type && value == other.value;
    }
    bool Token::operator!=(const Token& other) const {
        return !(*this == other);
    }
}