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

#ifndef MathLib_RawThreadWrapper_H
#define MathLib_RawThreadWrapper_H
#include "Thread.hpp"
#include "Host.hpp"

namespace MathLib {
    struct RawThreadWrapper : Thread {
        RawThreadWrapper(void);
        RawThreadWrapper(Thread* raw);
        virtual ~RawThreadWrapper(void) override;
        virtual void Run(const Function<void, Interval<ssize_t>>& function, const Interval<ssize_t>& interval) override;
        virtual void Join(void) override;

        private:
        Thread* raw;
    };
}

#endif