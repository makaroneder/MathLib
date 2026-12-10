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
#include "InterruptDescriptor.hpp"

InterruptDescriptor::InterruptDescriptor(void) : offset1(0), codeSegment(0), interruptStackTableOffset(0), reserved1(0), type(0), reserved3(0), ring(0), present(false), offset2(0), reserved2(0) {}
InterruptDescriptor::InterruptDescriptor(uintptr_t offset, uint16_t codeSegment, InterruptDescriptor::GateType gateType) : offset1(offset), codeSegment(codeSegment), interruptStackTableOffset(0), reserved1(0), type((uint8_t)gateType), reserved3(0), ring(0), present(true), offset2(offset >> 16), reserved2(0) {}

#endif