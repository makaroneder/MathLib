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

#ifndef MathLib_Interfaces_Sequence_WritableReverse_H
#define MathLib_Interfaces_Sequence_WritableReverse_H
#include "WritableSequence.hpp"

namespace MathLib {
    template <typename T>
    struct WritableReverseSequence : WritableSequence<T> {
        WritableReverseSequence(const WritableSequence<T>& sequence) : sequence(sequence) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return sequence.GetSize();
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return sequence.AtUnsafe(sequence.GetSize() - index - 1);
        }
        [[nodiscard]] virtual bool SetUnsafe(size_t index, const T& value) override {
            return sequence.SetUnsafe(sequence.GetSize() - index - 1, value);
        }
        [[nodiscard]] virtual bool Add(const T& value) override {
            if (!sequence.Add(value)) return false;
            const size_t size = sequence.GetSize();
            for (size_t i = size - 1; i; i--)
                if (!sequence.SetUnsafe(i, sequence.AtUnsafe(i - 1))) return false;
            return sequence.SetUnsafe(0, value);
        }
        [[nodiscard]] virtual bool Reset(void) override {
            return sequence.Reset();
        }

        private:
        const WritableSequence<T>& sequence;
    };
}

#endif