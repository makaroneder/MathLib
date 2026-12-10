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

#ifndef MathLib_Interfaces_Sequence_NonLinearCollection_H
#define MathLib_Interfaces_Sequence_NonLinearCollection_H
#include "WritableSequence.hpp"

namespace MathLib {
    template <typename T>
    struct NonLinearCollection : WritableSequence<T> {
        using Sequence<T>::At;
        using Sequence<T>::AtUnsafe;
        using Sequence<T>::operator[];
        [[nodiscard]] virtual T& AtUnsafe(size_t index) = 0;
        [[nodiscard]] virtual bool SetUnsafe(size_t index, const T& val) override {
            AtUnsafe(index) = val;
            return true;
        }
        [[nodiscard]] T& At(size_t index) {
            if (index < this->GetSize()) return AtUnsafe(index);
            Panic("Index out of bounds");
        }
        void Foreach(const Function<void, T&>& function) {
            const size_t size = this->GetSize();
            for (size_t i = 0; i < size; i++) function(AtUnsafe(i));
        }
        [[nodiscard]] T& operator[](size_t index) {
            return At(index);
        }
    };
}

#endif