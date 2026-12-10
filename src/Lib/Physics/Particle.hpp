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

#ifndef MathLib_Physics_Particle_H
#define MathLib_Physics_Particle_H
#include "../Geometry/LineShape.hpp"
#include "SIUnits.hpp"

namespace MathLib {
    template <typename T>
    struct Particle;
    template <typename T>
    struct Particle : Comparable<Particle<T>>, LineShape<T> {
        using Comparable<Particle<T>>::operator==;
        using Comparable<Particle<T>>::operator!=;
        Particle(const Matrix<T>& position = CreateVector<T>(0, 0, 0), bool fixed = false) : LineShape<T>(position), prevPosition(position), acceleration(CreateVector<T>(0, 0, 0)), fixed(fixed) {}
        [[nodiscard]] Matrix<T> GetPreviousPosition(void) const {
            return prevPosition;
        }
        [[nodiscard]] bool IsFixed(void) const {
            return fixed;
        }
        virtual void Update(const Second<T>& dt) {
            if (!fixed) {
                const Matrix<T> tmp = this->position;
                this->position = this->position * 2 - prevPosition + acceleration * dt.Pow(2).GetValue();
                prevPosition = tmp;
                acceleration = CreateVector<T>(0, 0, 0);
            }
        }
        void Accelerate(const Matrix<T>& acc) {
            if (!fixed) acceleration += acc;
        }
        [[nodiscard]] Matrix<T> GetAcceleration(void) const {
            return acceleration;
        }
        [[nodiscard]] virtual Array<Line<T>> ToLines(const Matrix<T>&) const override {
            return MakeArray<Line<T>>(Line<T>(prevPosition, this->position));
        }
        [[nodiscard]] virtual bool CollidesWith(const Shape<T>& other) const override {
            return this->position == ((const Particle<T>&)other).position;
        }
        [[nodiscard]] virtual bool Equals(const Particle<T>& other) const override {
            return Shape<T>::operator==(other) && fixed == other.fixed && prevPosition == other.prevPosition && acceleration == other.acceleration;
        }

        Matrix<T> prevPosition;

        private:
        Matrix<T> acceleration;
        bool fixed;
    };
}

#endif