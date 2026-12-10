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
#include "GeneralProtectionFault.hpp"
#include "SelectorErrorCode.hpp"
#include <String.hpp>

GeneralProtectionFault::GeneralProtectionFault(void) : Exception(Type::GeneralProtectionFault) {}
MathLib::String GeneralProtectionFault::GetPanicMessage(uintptr_t error) const {
    return "General protection fault detected\n"_M + ((SelectorErrorCode*)&error)->ToString() + '\n';
}

#endif