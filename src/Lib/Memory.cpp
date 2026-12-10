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

#include "Memory.hpp"

namespace MathLib {
    void MemoryCopy(const void* src, void* dst, size_t size) {
        #ifdef __x86_64__
        asm volatile("rep movsb" : "+D"(dst), "+S"(src), "+c"(size) :: "memory", "cc");
        #else
        const uint8_t* src8 = (const uint8_t*)src;
        uint8_t* dst8 = (uint8_t*)dst;
        for (size_t i = 0; i < size; i++) dst8[i] = src8[i];
        #endif
    }
    #ifdef __x86_64__
    template <>
    void MemorySet(void* dst, size_t size, uint8_t value) {
        asm volatile("rep stosb" : "+D"(dst), "+c"(size), "+a"(value) :: "memory", "cc");
    }
    template <>
    void MemorySet(void* dst, size_t size, uint16_t value) {
        asm volatile("rep stosw" : "+D"(dst), "+c"(size), "+a"(value) :: "memory", "cc");
    }
    template <>
    void MemorySet(void* dst, size_t size, uint32_t value) {
        asm volatile("rep stosl" : "+D"(dst), "+c"(size), "+a"(value) :: "memory", "cc");
    }
    template <>
    void MemorySet(void* dst, size_t size, uint64_t value) {
        asm volatile("rep stosq" : "+D"(dst), "+c"(size), "+a"(value) :: "memory", "cc");
    }
    #endif
    void MemorySet8(void* dst, size_t size, uint8_t value) {
        MemorySet<uint8_t>(dst, size, value);
    }
    void MemorySet16(void* dst, size_t size, uint16_t value) {
        MemorySet<uint16_t>(dst, size, value);
    }
    void MemorySet32(void* dst, size_t size, uint32_t value) {
        MemorySet<uint32_t>(dst, size, value);
    }
    void MemorySet64(void* dst, size_t size, uint64_t value) {
        MemorySet<uint64_t>(dst, size, value);
    }
}