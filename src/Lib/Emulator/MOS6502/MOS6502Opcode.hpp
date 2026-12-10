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

#ifndef MathLib_Emulator_MOS6502_Opcode_H
#define MathLib_Emulator_MOS6502_Opcode_H
#include <stdint.h>

namespace MathLib {
    enum class MOS6502Opcode : uint8_t {
        Break = 0x00, // TODO:
        OrAIndirectX,
        OrAZeroPage = 0x05,
        ArithmeticShiftLeftZeroPage,
        PushFlags = 0x08, // TODO:
        OrAImmediate,
        ArithmeticShiftLeftImplied,
        OrAAbsolute = 0x0d,
        ArithmeticShiftLeftAbsolute,
        BranchOnPlus = 0x10, // TODO:
        OrAIndirectY,
        OrAZeroPageX = 0x15,
        ArithmeticShiftLeftZeroPageX,
        ClearCarry = 0x18,
        OrAAbsoluteY,
        OrAAbsoluteX = 0x1d,
        ArithmeticShiftLeftAbsoluteX,
        // TODO: 0x20+
    };
}

#endif