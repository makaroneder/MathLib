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

#include "ShiftingQueue.hpp"

namespace MathLib {
    ShiftingQueue::ShiftingQueue(JobArray* base, ssize_t shift) : base(base), shift(shift) {}
    ShiftingQueue::~ShiftingQueue(void) {
        delete base;
    }
    bool ShiftingQueue::IsEmpty(void) const {
        return base->IsEmpty();
    }
    bool ShiftingQueue::Add(Job* job) {
        return base->Add(job);
    }
    QueueState ShiftingQueue::RunQueueInternal(void) {
        const QueueState ret = base->RunQueueInternal();
        const size_t size = base->jobs.GetSize();
        Array<Job*> jobs = Array<Job*>(size);
        for (size_t i = 0; i < size; i++) {
            const ssize_t index = (ssize_t)(shift + i) % (ssize_t)size;
            jobs.AtUnsafe(index < 0 ? index + size : index) = base->jobs.AtUnsafe(i);
        }
        base->jobs = jobs;
        return ret;
    }
}