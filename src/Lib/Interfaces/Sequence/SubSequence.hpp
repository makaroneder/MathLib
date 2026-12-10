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

#ifndef MathLib_Interfaces_Sequence_Sub_H
#define MathLib_Interfaces_Sequence_Sub_H
#include "Sequence.hpp"
#include "../../Interval.hpp"

namespace MathLib {
    template <typename T>
    struct SubSequence : Sequence<T> {
        SubSequence(const Sequence<T>& sequence, size_t start, size_t end) : interval(start, end), sequence(sequence) {
            if (interval.GetMax() > sequence.GetSize()) Panic("Sub sequence is out of bounds");
        }
        SubSequence(const Sequence<T>& sequence, const Interval<size_t>& interval) : interval(interval), sequence(sequence) {
            if (interval.GetMax() > sequence.GetSize()) Panic("Sub sequence is out of bounds");
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return interval.GetSize();
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return sequence.AtUnsafe(interval.GetMin() + index);
        }
        [[nodiscard]] SubSequence<T> Restrict(const Interval<size_t>& restriction) const {
            if (restriction.GetMax() > GetSize()) Panic("Restriction is out of bounds");
            return SubSequence<T>(sequence, Interval<size_t>(interval.GetMin() + restriction.GetMin(), interval.GetMin() + restriction.GetMax()));
        }
        [[nodiscard]] SubSequence<T> Restrict(size_t start, size_t end) const {
            if (end > GetSize()) Panic("Restriction is out of bounds");
            return SubSequence<T>(sequence, Interval<size_t>(interval.GetMin() + start, interval.GetMin() + end));
        }

        private:
        Interval<size_t> interval;
        const Sequence<T>& sequence;
    };
}

#endif