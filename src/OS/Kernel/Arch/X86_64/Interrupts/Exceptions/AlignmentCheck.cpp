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
#include "AlignmentCheck.hpp"
#include "../../ControlRegisters.hpp"
#include "../../CPU.hpp"
#include <Emulator/X86/X86Flags.hpp>

AlignmentCheck::AlignmentCheck(void) : Exception(Type::AlignmentCheck) {}
bool AlignmentCheck::Enable(void) {
    const MathLib::Expected<uintptr_t> tmp = GetControlRegister(0);
    if (!tmp.HasValue()) return false;
    if (!SetControlRegister(0, tmp.Get() | 1 << (uint8_t)ControlRegister0::AlignmentMask)) return false;
    MathLib::X86Flags flags = GetFlags();
    flags.alignmentCheck = true;
    SetFlags(flags.value);
    return true;
}
MathLib::String AlignmentCheck::GetPanicMessage(uintptr_t) const {
    return "Unaligned memory data reference detected\n";
}

#endif