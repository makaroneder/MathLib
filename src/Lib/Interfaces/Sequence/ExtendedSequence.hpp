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

#ifndef MathLib_Interfaces_Sequence_Extended_H
#define MathLib_Interfaces_Sequence_Extended_H
#include "Sequence.hpp"

namespace MathLib {
    template <typename T>
    struct ExtendedSequence : Sequence<T> {
        ExtendedSequence(const Sequence<T>& sequence, const T& element, size_t size) : element(element), size(size), sequence(sequence) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return sequence.GetSize() + size;
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return index < sequence.GetSize() ? sequence.AtUnsafe(index) : element;
        }

        private:
        T element;
        size_t size;
        const Sequence<T>& sequence;
    };
}

#endif