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

#include "LinearAllocator.hpp"
#include "../Typedefs.hpp"

namespace MathLib {
    LinearAllocator::LinearAllocator(void* buffer, size_t size) : BufferAllocator(buffer, size), offset(0) {}
    LinearAllocator::LinearAllocator(Allocator* allocator, size_t size) : BufferAllocator(allocator, size), offset(0) {}
    bool LinearAllocator::Align(size_t align) {
        const size_t tmp = offset;
        const uintptr_t buff = (uintptr_t)buffer;
        while (offset < size && (buff + offset) % align) offset++;
        if (offset < size) return true;
        offset = tmp;
        return false;
    }
    bool LinearAllocator::Save(Writable& file) const {
        return BufferAllocator::Save(file) && file.Write<size_t>(offset);
    }
    bool LinearAllocator::Load(Readable& file) {
        return BufferAllocator::Load(file) && file.Read<size_t>(offset);
    }
    void* LinearAllocator::Alloc(size_t size) {
        if (this->size < offset + size) return nullptr;
        uint8_t* const ret = (uint8_t*)buffer + offset;
        offset += size;
        return ret;
    }
    bool LinearAllocator::Dealloc(void* ptr) {
        return IsBetween((uintptr_t)ptr, (uintptr_t)buffer, (uintptr_t)buffer + size);
    }
    size_t LinearAllocator::GetFreeMemory(void) const {
        return size - offset;
    }
}