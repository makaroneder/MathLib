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

#ifndef MathLib_String_H
#define MathLib_String_H
#include "Typedefs.hpp"

namespace MathLib {
    [[nodiscard]] String Erase(const Sequence<char>& str, size_t pos, size_t len);
    [[nodiscard]] String SubString(const Sequence<char>& str, size_t pos, size_t len);
    [[nodiscard]] Array<String> Split(const Sequence<char>& str, const Sequence<char>& delim, bool preserveDelim);
    [[nodiscard]] String ToString(size_t x, size_t base, size_t size = 0);
    [[nodiscard]] String SignedToString(ssize_t x, size_t base, size_t size = 0);
    [[nodiscard]] String BoolToString(bool x);
    [[nodiscard]] size_t StringToNumber(const Sequence<char>& str, size_t base);
    [[nodiscard]] String DumpMemory(uintptr_t addr, size_t size, size_t lineSize, bool printASCII, const String& padding = "");
    template <typename T>
    [[nodiscard]] String DumpMemory(const Collection<T>& array, size_t lineSize, bool printASCII, const String& padding = "") {
        return DumpMemory((uintptr_t)array.GetValue(), array.GetSize() * sizeof(T), lineSize, printASCII, padding);
    }
    [[nodiscard]] bool Match(const Sequence<char>& str, const Sequence<char>& pattern);
}

#endif