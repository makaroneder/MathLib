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
#include "DivisionError.hpp"

DivisionError::DivisionError(void) : Exception(Type::DivisionError) {}
MathLib::String DivisionError::GetPanicMessage(uintptr_t) const {
    return "Division error detected\n";
}
void DivisionError::Trigger(Registers regs) {
    // TODO: Set r11-15
    asm volatile (
        "mov %1, %%r8\n"
        "mov %2, %%r9\n"
        "mov %3, %%r10\n"
        "idiv %0" : : "r"(0), "r"(regs.r8), "r"(regs.r9), "r"(regs.r10),
        "a"(regs.a), "b"(regs.b), "c"(regs.c), "d"(regs.d), "S"(regs.si), "D"(regs.di) :
        "r8", "r9", "r10"
    );
}

#endif