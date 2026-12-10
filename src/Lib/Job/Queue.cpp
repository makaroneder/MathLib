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

#include "Queue.hpp"

namespace MathLib {
    JobState Queue::RunInternal(void) {
        if (IsEmpty()) return JobState::Done;
        const QueueState queueState = RunQueueInternal();
        switch (queueState.state) {
            case JobState::Failed: {
                delete queueState.job;
                return JobState::Failed;
            }
            case JobState::Running: return JobState::Running;
            case JobState::Done: {
                delete queueState.job;
                return IsEmpty() ? JobState::Done : JobState::Running;
            }
            default: return JobState::Failed;
        }
    }
}