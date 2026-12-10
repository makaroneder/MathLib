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

#ifndef NeuralNetwork_H
#define NeuralNetwork_H
#include "NeuralNetworkNode.hpp"
#include "Point.hpp"
#include <Interfaces/FunctionT.hpp>

template <typename T>
struct NeuralNetwork : NeuralNetworkNode<T> {
    NeuralNetwork(NeuralNetworkNode<T>* element) : element(element) {
        if (!element) MathLib::Panic("Null network node provided");
    }
    virtual ~NeuralNetwork(void) override {
        delete element;
    }
    virtual NeuralNetworkNode<T>* Copy(void) const override {
        return new NeuralNetwork(element->Copy());
    }
    virtual size_t GetInputWidth(void) const override {
        return element->GetInputWidth();
    }
    virtual size_t GetInputHeight(void) const override {
        return element->GetInputHeight();
    }
    virtual size_t GetOutputWidth(void) const override {
        return element->GetOutputWidth();
    }
    virtual size_t GetOutputHeight(void) const override {
        return element->GetOutputHeight();
    }
    virtual MathLib::Matrix<DualNumber<T>> Evaluate(const MathLib::Matrix<DualNumber<T>>& input) const override {
        return element->Evaluate(input);
    }
    virtual void Train(const MathLib::Function<DualNumber<T>>& func) override {
        element->Train(func);
    }
    void TrainMeanSquaredError(const MathLib::Sequence<Point<MathLib::Matrix<DualNumber<T>>>>& data, const T& rate) {
        const auto& func = MathLib::MakeFunctionT<DualNumber<T>>([this, &data, rate](void) -> DualNumber<T> {
            const size_t size = data.GetSize();
            DualNumber<T> sum;
            for (size_t i = 0; i < size; i++) {
                const Point<MathLib::Matrix<DualNumber<T>>> point = data.AtUnsafe(i);
                sum += (point.y - Evaluate(point.x)).GetLengthSquared();
            }
            return sum * rate / size;
        });
        element->Train(func);
    }

    private:
    NeuralNetworkNode<T>* element;
};

#endif