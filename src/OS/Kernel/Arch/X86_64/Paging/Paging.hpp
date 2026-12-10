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
#ifndef Paging_H
#define Paging_H
#include "PageTable.hpp"
#include <Allocator/Allocator.hpp>

void PreparePaging(void);
[[nodiscard]] size_t GetPageSize(void);
[[nodiscard]] size_t GetRequiredMemorySizeToMap(uintptr_t address);
[[nodiscard]] bool Map(MathLib::Allocator& allocator, PageTable* pml4, uintptr_t address);

#endif
#endif