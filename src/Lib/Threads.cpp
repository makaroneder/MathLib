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

#include "Threads.hpp"

namespace MathLib {
    Threads::Threads(size_t size) {
        if (size > GetThreadCount()) Panic("Too many threads requested");
        for (size_t i = 0; i < size; i++) {
            Thread* thread = AllocThread();
            if (!thread || !threads.Add(thread)) Panic("Failed to allocate memory for thread");
        }
    }
    Threads::~Threads(void) {
        for (Thread*& thread : threads) DeallocThread(thread);
    }
    void Threads::Run(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval) {
        const Array<Interval<ssize_t>> intervals = SplitJob(interval, threads.GetSize());
        for (size_t i = 0; i < threads.GetSize(); i++) threads.AtUnsafe(i)->Run(function, intervals.AtUnsafe(i));
    }
    void Threads::Join(void) {
        for (Thread*& thread : threads) thread->Join();
    }
}