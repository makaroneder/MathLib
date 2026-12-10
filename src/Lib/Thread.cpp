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

#include "DummyThread.hpp"
#include "Threads.hpp"

namespace MathLib {
    void Thread::RunAndJoin(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval) {
        Run(function, interval);
        Join();
    }
    void RunParallel(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval) {
        const size_t threads = GetThreadCount();
        Thread* thread = threads ? (Thread*)new Threads(threads) : (Thread*)new DummyThread();
        thread->RunAndJoin(function, interval);
        delete thread;
    }
    Array<Interval<ssize_t>> SplitJob(const Interval<ssize_t>& interval, size_t threads) {
        Array<Interval<ssize_t>> ret = Array<Interval<ssize_t>>(threads);
        const num_t step = interval.GetSize() / threads;
        for (size_t i = 0; i < threads; i++) {
            const num_t sectionStart = interval.GetMin() + i * step;
            ret.At(i) = Interval<ssize_t>(sectionStart, (i == threads - 1) ? interval.GetMax() : sectionStart + step - 1);
        }
        return ret;
    }
}