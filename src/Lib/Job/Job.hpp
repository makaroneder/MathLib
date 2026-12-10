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

#ifndef MathLib_Job_H
#define MathLib_Job_H
#include "JobState.hpp"
#include "../Allocator/Allocatable.hpp"

namespace MathLib {
    struct Job : Allocatable {
        Job(void);
        [[nodiscard]] size_t GetState(void) const;
        [[nodiscard]] JobState Step(void);
        [[nodiscard]] bool Run(void);

        protected:
        [[nodiscard]] virtual JobState RunInternal(void) = 0;

        private:
        size_t state;
    };
}

#endif