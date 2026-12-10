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

#ifndef DiscreteTransform_H
#define DiscreteTransform_H
#include <Typedefs.hpp>

template <typename T>
struct DiscreteTransform {
    [[nodiscard]] virtual MathLib::Array<T> Transform(const MathLib::Sequence<T>& input) const = 0;
    [[nodiscard]] virtual MathLib::Array<T> InverseTransform(const MathLib::Sequence<T>& input) const = 0;
    MathLib::Array<T> CheckTransformation(const MathLib::Sequence<T>& input) const {
        return InverseTransform(Transform(input));
    }
    bool TestTransformation(const MathLib::Sequence<T>& input) const {
        const size_t size = input.GetSize();
        const MathLib::Array<T> tmp = CheckTransformation(input);
        if (size != tmp.GetSize()) return false;
        for (size_t i = 0; i < size; i++)
            if (!MathLib::FloatsEqual<T>(tmp.At(i), input.At(i))) return false;
        return true;
    }
};

#endif