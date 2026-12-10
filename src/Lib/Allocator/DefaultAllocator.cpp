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

#include "DefaultAllocator.hpp"
#include <stdint.h>

namespace MathLib {
    void* DefaultAllocator::Alloc(size_t size) {
        return ::operator new(size);
    }
    bool DefaultAllocator::Dealloc(void* ptr) {
        ::operator delete(ptr);
        return true;
    }
    size_t DefaultAllocator::GetFreeMemory(void) const {
        return SIZE_MAX;
    }
    size_t DefaultAllocator::GetSize(void) const {
        return SIZE_MAX;
    }
}