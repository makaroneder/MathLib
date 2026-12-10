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

#ifndef MathLib_Interfaces_Sequence_Random_H
#define MathLib_Interfaces_Sequence_Random_H
#include "../../Interval.hpp"

namespace MathLib {
    template <typename T>
    struct RandomSequence : Sequence<T> {
        RandomSequence(const Interval<T>& interval, size_t size) : interval(interval), size(size) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return size;
        }
        [[nodiscard]] virtual T AtUnsafe(size_t) const override {
            return interval.Random();
        }

        private:
        Interval<T> interval;
        size_t size;
    };
}

#endif