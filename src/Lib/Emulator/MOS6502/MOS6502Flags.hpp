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

#ifndef MathLib_Emulator_MOS6502_Flags_H
#define MathLib_Emulator_MOS6502_Flags_H
#include <stdint.h>

namespace MathLib {
    union MOS6502Flags {
        uint8_t value;
        struct {
            bool carry : 1;
            bool zero : 1;
            bool interruptDisable : 1;
            bool decimal : 1;
            bool breakFlag : 1;
            bool reserved : 1;
            bool overflow : 1;
            bool negative : 1;
        } __attribute__((packed));
        MOS6502Flags(uint8_t value = 0);
    } __attribute__((packed));
}

#endif