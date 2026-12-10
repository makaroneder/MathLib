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

#ifndef Memory_H
#define Memory_H
#include <Allocator/MultiAllocator.hpp>
#include <Typedefs.hpp>

extern MathLib::MultiAllocator allocator;
extern size_t memorySize;

[[nodiscard]] bool AddMemoryRegion(uintptr_t address, size_t size);
[[nodiscard]] MathLib::String ReportFreeMemory(void);
extern "C" [[nodiscard]] void* memcpy(void* dst, const void* src, size_t size);
extern "C" [[nodiscard]] void* memset(void* dst, int value, size_t size);
extern "C" [[nodiscard]] void* memmove(void* dst, const void* src, size_t size);
extern "C" [[nodiscard]] int memcmp(const void* a, const void* b, size_t size);

#endif