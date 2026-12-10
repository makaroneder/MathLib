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
#include "PIC8259.hpp"
#include "../IO.hpp"
#include <Host.hpp>

bool PIC8259::Init(uint8_t base_) {
    if (base_ % 8 != 0) return false;
    base = base_;
    WritePort<uint8_t>((uint16_t)Ports::MasterCommand, (1 << (uint8_t)InitializationControlWord1::Initialize) | (1 << (uint8_t)InitializationControlWord1::UseInitializationControlWord4));
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::SlaveCommand, (1 << (uint8_t)InitializationControlWord1::Initialize) | (1 << (uint8_t)InitializationControlWord1::UseInitializationControlWord4));
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::MasterData, base);
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::SlaveData, base + 8);
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::MasterData, 4);
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::SlaveData, 2);
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::MasterData, 1 << (uint8_t)InitializationControlWord4::Mode8086);
    IOWait();
    WritePort<uint8_t>((uint16_t)Ports::SlaveData, 1 << (uint8_t)InitializationControlWord4::Mode8086);
    IOWait();
    return UpdateMask();
}
uint8_t PIC8259::GetBase(void) const {
    return base;
}
bool PIC8259::SendEndOfInterrupt(uint8_t irq) {
    if (irq > 15) return false;
    if (irq >= 8) WritePort<uint8_t>((uint16_t)Ports::SlaveCommand, (uint8_t)Command::EndOfInterrupt);
    WritePort<uint8_t>((uint16_t)Ports::MasterCommand, (uint8_t)Command::EndOfInterrupt);
    return true;
}
bool PIC8259::SetMask(uint16_t mask) {
    WritePort<uint8_t>((uint16_t)Ports::MasterData, mask);
    WritePort<uint8_t>((uint16_t)Ports::SlaveData, mask >> 8);
    return true;
}

#endif