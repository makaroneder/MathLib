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

#ifndef MathLib_CharBuffer_H
#define MathLib_CharBuffer_H
#include "Buffer.hpp"
#include "Interfaces/Orderable.hpp"

namespace MathLib {
    struct CharBuffer;
    struct CharBuffer : Buffer<char>, Orderable<CharBuffer>, Comparable<const char*> {
        using Sequence<char>::operator==;
        using Sequence<char>::operator!=;
        using Comparable<const char*>::operator==;
        using Comparable<const char*>::operator!=;
        using Collection<char>::operator+=;
        CharBuffer(void);
        CharBuffer(const char* str);
        CharBuffer(const char* str, size_t size);
        CharBuffer(char chr);
        [[nodiscard]] virtual bool LessThanEqual(const CharBuffer& other) const override;
        [[nodiscard]] virtual bool Equals(const char* const& other) const override;
        CharBuffer& operator+=(const char* other);
        [[nodiscard]] CharBuffer operator+(const Sequence<char>& other) const;
        [[nodiscard]] CharBuffer operator+(const char* other) const;
        [[nodiscard]] CharBuffer operator+(char chr) const;
    };
}

#endif