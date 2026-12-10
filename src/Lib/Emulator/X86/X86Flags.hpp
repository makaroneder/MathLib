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

#ifndef MathLib_Emulator_X86_Flags_H
#define MathLib_Emulator_X86_Flags_H
#include <stdint.h>

namespace MathLib {
    union X86Flags {
        uint64_t value;
        struct {
            bool carry : 1;
            bool reserved1 : 1;
            bool parity : 1;
            bool reserved2 : 1;
            bool auxiliaryCarry : 1;
            bool reserved3: 1;
            bool zero : 1;
            bool sign : 1;
            bool trap : 1;
            bool interruptEnable : 1;
            bool direction : 1;
            bool overflow : 1;
            uint8_t ioPrivilege : 2;
            bool nestedTask : 1;
            bool reserved4: 1;
            bool resume : 1;
            bool virtual8086 : 1;
            bool alignmentCheck : 1;
            bool virtualInterrupt : 1;
            bool virtualInterruptPending : 1;
            bool id : 1;
            uint64_t reserved5 : 42;
        } __attribute__((packed));
        X86Flags(uint64_t value = 0);
    } __attribute__((packed));
}

#endif