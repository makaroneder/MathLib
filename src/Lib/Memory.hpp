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

#ifndef MathLib_Memory_H
#define MathLib_Memory_H
#include <stddef.h>
#include <stdint.h>

namespace MathLib {
    void MemoryCopy(const void* src, void* dst, size_t size);
    void MemorySet8(void* dst, size_t size, uint8_t value);
    void MemorySet16(void* dst, size_t size, uint16_t value);
    void MemorySet32(void* dst, size_t size, uint32_t value);
    void MemorySet64(void* dst, size_t size, uint64_t value);
    template <typename T>
    #ifdef __x86_64__
    void MemorySet(void* dst, size_t size, T value);
    #else
    void MemorySet(void* dst, size_t size, T value) {
        T* dst8 = (T*)dst;
        for (size_t i = 0; i < size; i++) dst8[i] = value;
    }
    #endif
}

#endif