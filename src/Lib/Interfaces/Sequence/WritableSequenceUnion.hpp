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

#ifndef MathLib_Interfaces_Sequence_WritableUnion_H
#define MathLib_Interfaces_Sequence_WritableUnion_H
#include "WritableSequence.hpp"

namespace MathLib {
    template <typename T>
    struct WritableSequenceUnion : WritableSequence<T> {
        WritableSequenceUnion(const WritableSequence<T>& sequence1, const WritableSequence<T>& sequence2) : sequence1(sequence1), sequence2(sequence2) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return sequence1.GetSize() + sequence2.GetSize();
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            const size_t tmp = sequence1.GetSize();
            return index < tmp ? sequence1.AtUnsafe(index) : sequence2.AtUnsafe(index - tmp);
        }
        [[nodiscard]] virtual bool SetUnsafe(size_t index, const T& value) override {
            const size_t tmp = sequence1.GetSize();
            return index < tmp ? sequence1.SetUnsafe(index, value) : sequence2.SetUnsafe(index - tmp, value);
        }
        [[nodiscard]] virtual bool Add(const T& value) override {
            return sequence2.Add(value);
        }
        [[nodiscard]] virtual bool Reset(void) override {
            return sequence1.Reset() && sequence2.Reset();
        }

        private:
        const WritableSequence<T>& sequence1;
        const WritableSequence<T>& sequence2;
    };
}

#endif