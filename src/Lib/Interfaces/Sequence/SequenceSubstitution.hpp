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

#ifndef MathLib_Interfaces_Sequence_Substitution_H
#define MathLib_Interfaces_Sequence_Substitution_H
#include "Sequence.hpp"

namespace MathLib {
    template <typename T>
    struct SequenceSubstitution : Sequence<T> {
        SequenceSubstitution(const Sequence<T>& sequence, const T& value, size_t index) : sequence(sequence), value(value), index(index) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return sequence.GetSize();
        }
        [[nodiscard]] virtual T AtUnsafe(size_t i) const override {
            return i == index ? value : sequence.AtUnsafe(i);
        }

        private:
        const Sequence<T>& sequence;
        T value;
        size_t index;
    };
}

#endif