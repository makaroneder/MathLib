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
#include "MachineCheck.hpp"
#include "../../ControlRegisters.hpp"

MachineCheck::MachineCheck(void) : Exception(Type::MachineCheck) {}
bool MachineCheck::Enable(void) {
    const MathLib::Expected<uintptr_t> tmp = GetControlRegister(4);
    if (!tmp.HasValue()) return false;
    return SetControlRegister(4, tmp.Get() | 1 << (uint8_t)ControlRegister4::MachineCheckException);
}
MathLib::String MachineCheck::GetPanicMessage(uintptr_t) const {
    return "CPU internal error detected\n";
}

#endif