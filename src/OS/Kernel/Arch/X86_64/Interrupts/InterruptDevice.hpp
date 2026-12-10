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

#ifdef __x86_64__
#ifndef InterruptDevice_H
#define InterruptDevice_H
#include "../Registers.hpp"

struct InterruptDevice : MathLib::Allocatable {
    virtual void OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) = 0;
};
enum class IRQ : uint8_t {
    PIT = 0,
    FirstPS2,
    Cascade,
    COM2,
    COM1,
    LPT2,
    Floppy,
    LPT1,
    RTC,
    SecondPS2 = 12,
    FPU,
    ATA1,
    ATA2,
};
void RegisterInterruptDevice(uintptr_t interrupt, InterruptDevice* device);
[[nodiscard]] bool RegisterIRQDevice(IRQ irq, InterruptDevice* device);

#endif
#endif