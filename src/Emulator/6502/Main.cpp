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

#include <Interfaces/Sequence/VariadicSequence.hpp>
#include <Emulator/MOS6502/MOS6502Opcode.hpp>
#include <Emulator/MOS6502/MOS6502.hpp>
#include <FileSystem/FileSystem.hpp>
#include <Logger.hpp>

void Main(int, char**, MathLib::FileSystem&) {
    MathLib::MOS6502 mos6502 = MathLib::MOS6502(MathLib::VariadicSequence<uint8_t,
        (uint8_t)MathLib::MOS6502Opcode::OrAZeroPage, 0x00
    >());
    if (!mos6502.Run()) MathLib::Panic("Failed to update emulator");
    LogString("State: ");
    LogString(mos6502.ToString());
    LogChar('\n');
}