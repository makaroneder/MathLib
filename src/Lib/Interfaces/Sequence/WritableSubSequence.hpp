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

#ifndef MathLib_Interfaces_Sequence_WritableSub_H
#define MathLib_Interfaces_Sequence_WritableSub_H
#include "WritableSequence.hpp"
#include "../../Interval.hpp"

namespace MathLib {
    template <typename T>
    struct WritableSubSequence : WritableSequence<T> {
        WritableSubSequence(const WritableSequence<T>& sequence, const Interval<size_t>& interval) : interval(interval), sequence(sequence) {
            if (interval.GetMax() > sequence.GetSize()) Panic("Sub sequence is out of bounds");
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return interval.GetSize();
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return sequence.AtUnsafe(interval.GetMin() + index);
        }
        [[nodiscard]] virtual bool SetUnsafe(size_t index, const T& value) override {
            return sequence.SetUnsafe(interval.GetMin() + index, value);
        }
        [[nodiscard]] virtual bool Add(const T& value) override {
            if (interval.GetMax() == sequence.GetSize() && !sequence.Add(value)) return false;
            interval.max++;
            return true;
        }
        [[nodiscard]] virtual bool Reset(void) override {
            interval.max = interval.min;
            return true;
        }

        private:
        Interval<size_t> interval;
        const WritableSequence<T>& sequence;
    };
}

#endif