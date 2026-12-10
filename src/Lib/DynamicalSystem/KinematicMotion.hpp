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

#ifndef MathLib_DynamicalSystem_KinematicMotion_H
#define MathLib_DynamicalSystem_KinematicMotion_H
#include "DynamicalSystem.hpp"

namespace MathLib {
    template <typename T>
    struct KinematicMotion : DynamicalSystem<T> {
        KinematicMotion(const Sequence<Matrix<T>>& data) : data(CollectionToArray<Matrix<T>>(data)) {    }
        virtual Matrix<T> Update(const T& dt) override {
            data.At(data.GetSize() - 1) = GetFinal();
            for (size_t i = data.GetSize() - 1; i; i--) data.At(i - 1) += data.At(i) * dt;
            return data.At(0);
        }

        protected:
        [[nodiscard]] virtual Matrix<T> GetFinal(void) = 0;

        private:
        Array<Matrix<T>> data;
    };
}

#endif