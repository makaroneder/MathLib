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

#ifndef DiscreteSineTransform3_H
#define DiscreteSineTransform3_H
#include "DiscreteTransform.hpp"
#include <Math/Trigonometry.hpp>

template <typename T>
struct DiscreteSineTransform2;
template <typename T>
struct DiscreteSineTransform3 : DiscreteTransform<T> {
    [[nodiscard]] virtual MathLib::Array<T> Transform(const MathLib::Sequence<T>& input) const override {
        const size_t size = input.GetSize();
        const T multiplier = MathLib::pi / size;
        MathLib::Array<T> ret = MathLib::Array<T>(size);
        for (size_t i = 0; i < size; i++) {
            const T tmp = multiplier * (i + 0.5);
            ret.At(i) = MathLib::Pow(-1, i) * input.At(size - 1) / 2;
            for (size_t j = 0; j < size - 1; j++) ret.At(i) += input.At(j) * MathLib::Sin(tmp * (j + 1));
        }
        return ret;
    }
    [[nodiscard]] virtual MathLib::Array<T> InverseTransform(const MathLib::Sequence<T>& input) const override {
        const size_t size = input.GetSize();
        const T multiplier = 2.0 / size;
        MathLib::Array<T> ret = DiscreteSineTransform2<T>().Transform(input);
        for (T& x : ret) x *= multiplier;
        return ret;
    }
};

#endif