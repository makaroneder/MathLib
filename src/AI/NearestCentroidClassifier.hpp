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

#ifndef NearestCentroidClassifier_H
#define NearestCentroidClassifier_H
#include "SupervisedClassifier.hpp"
#include "NearestCentroidClassifierLabel.hpp"
#include <Interfaces/Sequence/TransformSequence.hpp>
#include <FunctionT.hpp>

template <typename T>
struct NearestCentroidClassifier : SupervisedClassifier<T> {
    NearestCentroidClassifier(void) : labels() {}
    NearestCentroidClassifier(const MathLib::Array<NearestCentroidClassifierLabel<T>>& labels) : labels(labels) {}
    virtual size_t Classify(const MathLib::Sequence<T>& data) override {
        return MathLib::TransformSequence<T, NearestCentroidClassifierLabel<T>>(labels,
            MathLib::MakeFunctionT<T, NearestCentroidClassifierLabel<T>>([&data](NearestCentroidClassifierLabel<T> label) -> T {
                return label.GetDistanceSquared(data);
            })
        ).GetIndexOfMin();
    }
    virtual bool Train(const MathLib::Sequence<T>& data, size_t label) override {
        const size_t size = labels.GetSize();
        if (label < size) return labels.AtUnsafe(label).Add(data);
        for (size_t i = size; i < label; i++)
            if (!labels.Add(NearestCentroidClassifierLabel<T>())) return false;
        return labels.Add(NearestCentroidClassifierLabel<T>(data));
    }

    private:
    MathLib::Array<NearestCentroidClassifierLabel<T>> labels;
};

#endif