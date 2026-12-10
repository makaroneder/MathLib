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
#include "GDTEntry.hpp"

uint32_t GDTEntry::GetBase(void) const {
    return (base2 << 24) | base1;
}
void GDTEntry::SetBase(uint32_t base) {
    base1 = base;
    base2 = base >> 24;
}
bool GDTEntry::SetLimit(uint32_t limit) {
    uint32_t mask = 0;
    for (uint8_t i = 20; i < 32; i++) mask |= (1 << i);
    if (limit & mask) return false;
    limit1 = limit;
    limit2 = limit >> 16;
    return true;
}

#endif