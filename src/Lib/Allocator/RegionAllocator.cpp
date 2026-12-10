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

#include "RegionAllocator.hpp"
#include "../Host.hpp"

namespace MathLib {
    RegionAllocator::Region::Region(size_t size, bool free) : size(size), free(free) {}
    RegionAllocator::RegionAllocator(void* buffer, size_t size) : BufferAllocator(buffer, size) {
        if (size <= sizeof(Region)) Panic("Not enough memory for allocator");
        *(Region*)buffer = Region(size, true);
    }
    RegionAllocator::RegionAllocator(Allocator* allocator, size_t size) : BufferAllocator(allocator, size) {
        if (size <= sizeof(Region)) Panic("Not enough memory for allocator");
        *(Region*)buffer = Region(size, true);
    }
    void* RegionAllocator::Alloc(size_t size) {
        size_t pos = 0;
        Region* ret = nullptr;
        while (pos < this->size) {
            Region* const region = (Region*)((uintptr_t)buffer + pos);
            pos += region->size + sizeof(Region);
            if (!region->free) continue;
            if (region->size == size) {
                ret = region;
                break;
            }
            if (region->size > size && (!ret || region->size < ret->size)) ret = region;
        }
        if (!ret) return nullptr;
        ret->free = false;
        uint8_t* const addr = (uint8_t*)ret + sizeof(Region);
        if (ret->size - size > sizeof(Region)) {
            *(Region*)(addr + size) = Region(ret->size - size - sizeof(Region), true);
            ret->size = size;
        }
        return addr;
    }
    bool RegionAllocator::Dealloc(void* ptr) {
        if (!ptr) return true;
        size_t pos = 0;
        Region* prev = nullptr;
        bool found = false;
        while (pos < size) {
            Region* const region = (Region*)((uintptr_t)buffer + pos);
            pos += region->size + sizeof(Region);
            if ((uintptr_t)region == (uintptr_t)ptr - sizeof(Region)) {
                if (region->free) return false;
                region->free = true;
                found = true;
            }
            if (region->free) {
                if (prev) prev->size += region->size + sizeof(Region);
                else prev = region;
            }
            else prev = nullptr;
        }
        return found;
    }
    size_t RegionAllocator::GetFreeMemory(void) const {
        uintptr_t pos = (uintptr_t)buffer;
        size_t ret = 0;
        while (pos < size) {
            const Region* const region = (const Region*)pos;
            pos += region->size + sizeof(Region);
            ret += region->size * region->free;
        }
        return ret;
    }
}