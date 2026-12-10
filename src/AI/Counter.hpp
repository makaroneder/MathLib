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

#ifndef Counter_H
#define Counter_H
#include <Typedefs.hpp>

template <typename T, typename Num>
struct Counter {
    [[nodiscard]] virtual Num Count(const MathLib::Sequence<T>& text, const MathLib::Sequence<T>& document, const MathLib::Sequence<MathLib::Array<T>>& documents) const = 0;
    [[nodiscard]] MathLib::Array<Num> ToVector(const MathLib::Sequence<MathLib::Array<T>>& texts, const MathLib::Sequence<T>& document, const MathLib::Sequence<MathLib::Array<T>>& documents) const {
        const size_t size = texts.GetSize();
        MathLib::Array<Num> ret = size;
        for (size_t i = 0; i < size; i++) ret.AtUnsafe(i) = Count(texts.AtUnsafe(i), document, documents);
        return ret;
    }
};

#endif