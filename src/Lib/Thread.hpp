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

#ifndef MathLib_Thread_H
#define MathLib_Thread_H
#include "Interval.hpp"

namespace MathLib {
    struct Thread : Allocatable {
        virtual void Run(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval) = 0;
        virtual void Join(void) = 0;
        void RunAndJoin(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval);
    };
    void RunParallel(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval);
    [[nodiscard]] Array<Interval<ssize_t>> SplitJob(const Interval<ssize_t>& interval, size_t threads);
}

#endif