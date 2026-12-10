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

#include "MultiAllocator.hpp"

namespace MathLib {
    MultiAllocator::MultiAllocator(void) : allocator1(nullptr), allocator2(nullptr) {}
    MultiAllocator::MultiAllocator(Allocator* allocator) : allocator1(allocator), allocator2(nullptr) {}
    MultiAllocator::MultiAllocator(Allocator* allocator1, Allocator* allocator2) : allocator1(allocator1), allocator2(allocator2) {}
    MultiAllocator::MultiAllocator(MultiAllocator&& other) : allocator1(other.allocator1), allocator2(other.allocator2) {
        other.allocator1 = other.allocator2 = nullptr;
    }
    MultiAllocator::~MultiAllocator(void) {
        if (allocator1) delete allocator1;
        if (allocator2) delete allocator2;
    }
    MultiAllocator& MultiAllocator::operator=(MultiAllocator&& other) {
        allocator1 = other.allocator1;
        allocator2 = other.allocator2;
        other.allocator1 = other.allocator2 = nullptr;
        return *this;
    }
    void* MultiAllocator::Alloc(size_t size) {
        if (allocator1) {
            void* const tmp = allocator1->Alloc(size);
            if (tmp) return tmp;
        }
        return allocator2 ? allocator2->Alloc(size) : nullptr;
    }
    bool MultiAllocator::Dealloc(void* ptr) {
        return (allocator1 && allocator1->Dealloc(ptr)) || (allocator2 && allocator2->Dealloc(ptr));
    }
    size_t MultiAllocator::GetFreeMemory(void) const {
        return (allocator1 ? allocator1->GetFreeMemory() : 0) + (allocator2 ? allocator2->GetFreeMemory() : 0);
    }
    size_t MultiAllocator::GetSize(void) const {
        return (allocator1 ? allocator1->GetSize() : 0) + (allocator2 ? allocator2->GetSize() : 0);
    }
    bool MultiAllocator::AddAllocator(Allocator* allocator) {
        if (!allocator) return false;
        if (!allocator1) {
            allocator1 = allocator;
            return true;
        }
        if (!allocator2) {
            allocator2 = allocator;
            return true;
        }
        MultiAllocator* const tmp = new MultiAllocator(allocator, allocator2);
        if (!tmp) return false;
        allocator2 = tmp;
        return true;
    }
}