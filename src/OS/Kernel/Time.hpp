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

#ifndef Time_H
#define Time_H
#include <Typedefs.hpp>

struct Timer : MathLib::Allocatable {
    Timer(void);
    [[nodiscard]] MathLib::num_t GetTime(void) const;
    void Sleep(MathLib::num_t duration);
    [[nodiscard]] virtual MathLib::num_t GetFrequency(void) const = 0;
    [[nodiscard]] virtual bool SetFrequency(MathLib::num_t frequency) = 0;

    protected:
    MathLib::num_t time;
};
extern Timer* mainTimer;

#endif