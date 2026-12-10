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

#include "MemoryAllocation.hpp"
#include <Typedefs.hpp>

void* operator new(size_t size) {
    return globalAllocator ? globalAllocator->Alloc(size) : globalAllocator;
}
void* operator new[](size_t size) {
    return globalAllocator ? globalAllocator->Alloc(size) : globalAllocator;
}
void* operator new(size_t size, std::align_val_t align) {
    if (!globalAllocator) return globalAllocator;
    uintptr_t tmp = (uintptr_t)globalAllocator->Alloc(size + (size_t)align - 1);
    while (tmp % (size_t)align) tmp++;
    return (void*)tmp;
}
void* operator new[](size_t size, std::align_val_t align) {
    if (!globalAllocator) return globalAllocator;
    uintptr_t tmp = (uintptr_t)globalAllocator->Alloc(size + (size_t)align - 1);
    while (tmp % (size_t)align) tmp++;
    return (void*)tmp;
}
void operator delete(void* ptr) {
    if (!globalAllocator || !globalAllocator->Dealloc(ptr)) MathLib::Panic("Failed to deallocate memory");
}
void operator delete[](void* ptr) {
    if (!globalAllocator || !globalAllocator->Dealloc(ptr)) MathLib::Panic("Failed to deallocate memory");
}
void operator delete(void* ptr, size_t) {
    if (!globalAllocator || !globalAllocator->Dealloc(ptr)) MathLib::Panic("Failed to deallocate memory");
}
void operator delete[](void* ptr, size_t) {
    if (!globalAllocator || !globalAllocator->Dealloc(ptr)) MathLib::Panic("Failed to deallocate memory");
}