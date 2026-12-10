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
#include "TSSEntry.hpp"

uint64_t TSSEntry::GetBase(void) const {
    return GDTEntry::GetBase() | ((uint64_t)base << 32);
}
void TSSEntry::SetBase(uint64_t base_) {
    GDTEntry::SetBase(base_);
    base = base_ >> 32;
}

#endif