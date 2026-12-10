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
#include "FADT.hpp"

FACS* FADT::GetFACS(void) {
    return (FACS*)(uintptr_t)facs;
}
MathLib::DSDT* FADT::GetDSDT(void) {
    return (MathLib::DSDT*)(uintptr_t)dsdt;
}
FACS* FADT2::GetFACS(void) {
    return facs2 ? (FACS*)facs2 : FADT::GetFACS();
}
MathLib::DSDT* FADT2::GetDSDT(void) {
    return dsdt2 ? (MathLib::DSDT*)dsdt2 : FADT::GetDSDT();
}

#endif