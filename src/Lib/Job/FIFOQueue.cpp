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

#include "FIFOQueue.hpp"

namespace MathLib {
    FIFOQueue::FIFOQueue(bool fifo) : fifo(fifo) {}
    QueueState FIFOQueue::RunQueueInternal(void) {
        const size_t size = jobs.GetSize();
        Job* job = jobs.At(fifo ? 0 : size - 1);
        const JobState state = job->Step();
        const QueueState ret = QueueState(job, state);
        if (state == JobState::Running) return ret;
        Array<Job*> tmp = Array<Job*>(size - 1);
        for (size_t i = 1; i < size; i++) tmp.AtUnsafe(i - 1) = jobs.AtUnsafe(i);
        jobs = tmp;
        return ret;
    }
}