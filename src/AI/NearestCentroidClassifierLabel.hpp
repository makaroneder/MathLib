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

#ifndef NearestCentroidClassifierLabel_H
#define NearestCentroidClassifierLabel_H
#include <Typedefs.hpp>

template <typename T>
struct NearestCentroidClassifierLabel;
template <typename T>
struct NearestCentroidClassifierLabel : MathLib::Comparable<NearestCentroidClassifierLabel<T>> {
    NearestCentroidClassifierLabel(void) : sum(), elements(0) {}
    NearestCentroidClassifierLabel(const MathLib::Array<T>& data) : sum(data), elements(1) {}
    NearestCentroidClassifierLabel(const MathLib::Sequence<T>& data) : sum(MathLib::CollectionToArray<T>(data)), elements(1) {}
    NearestCentroidClassifierLabel(const MathLib::Array<T>& sum, size_t elements) : sum(sum), elements(elements) {}
    [[nodiscard]] T GetDistanceSquared(const MathLib::Sequence<T>& data) const {
        const size_t size = sum.GetSize();
        if (data.GetSize() != size) return 0;
        T ret = 0;
        for (size_t i = 0; i < size; i++) {
            const T tmp = sum.AtUnsafe(i) / elements - data.AtUnsafe(i);
            ret += tmp * tmp;
        }
        return ret;
    }
    [[nodiscard]] bool Add(const MathLib::Sequence<T>& data) {
        const size_t size = sum.GetSize();
        if (data.GetSize() != size) return false;
        for (size_t i = 0; i < size; i++) sum.AtUnsafe(i) += data.AtUnsafe(i);
        ++elements;
        return true;
    }
    [[nodiscard]] virtual bool Equals(const NearestCentroidClassifierLabel<T>& other) const override {
        return elements == other.elements && sum == other.sum;
    }

    private:
    MathLib::Array<T> sum;
    size_t elements;
};

#endif