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
#include "Exception.hpp"
#include "../../Stack.hpp"
#include <Host.hpp>

Exception::Exception(Type type) : type(type) {
    RegisterInterruptDevice((uintptr_t)type, this);
}
Exception::~Exception(void) {
    RegisterInterruptDevice((uintptr_t)type, nullptr);
}
void Exception::OnInterrupt(uintptr_t, Registers* regs, uintptr_t error) {
    MathLib::Panic(GetPanicMessage(error) + "State: " + regs->ToX86State().ToString() + "\nStack trace: " + StackFrameToString((const StackFrame*)regs->bp));
}

#endif