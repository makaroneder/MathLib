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

#ifndef TfIdf_H
#define TfIdf_H
#include "Counter.hpp"
#include <Math/Log.hpp>

template <typename T, typename Num>
struct TfIdf : Counter<T, Num> {
    [[nodiscard]] virtual Num Count(const MathLib::Sequence<T>& text, const MathLib::Sequence<T>& document, const MathLib::Sequence<MathLib::Array<T>>& documents) const override {
        const Num freq = (Num)document.GetCountOf(text) / document.GetCountOfSubSequences(text.GetSize());
        const size_t documentsSize = documents.GetSize();
        size_t count = 0;
        for (size_t i = 0; i < documentsSize; i++) count += documents.AtUnsafe(i).Contains(text);
        return freq * MathLib::Log<Num>(10, (Num)documentsSize / count);
    }
};

#endif