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

#ifndef NeuralNetworkNode_H
#define NeuralNetworkNode_H
#include "DualNumber.hpp"
#include <Math/Matrix.hpp>

template <typename T>
struct NeuralNetworkNode {
    virtual ~NeuralNetworkNode(void) {}
    virtual NeuralNetworkNode<T>* Copy(void) const = 0;
    virtual size_t GetInputWidth(void) const = 0;
    virtual size_t GetInputHeight(void) const = 0;
    virtual size_t GetOutputWidth(void) const = 0;
    virtual size_t GetOutputHeight(void) const = 0;
    virtual MathLib::Matrix<DualNumber<T>> Evaluate(const MathLib::Matrix<DualNumber<T>>& input) const = 0;
    virtual void Train(const MathLib::Function<DualNumber<T>>& func) = 0;
};

#endif