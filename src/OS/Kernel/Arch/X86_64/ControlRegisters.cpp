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
#include "ControlRegisters.hpp"

MathLib::Expected<uintptr_t> GetControlRegister(uint8_t num) {
    uintptr_t val = 0;
    switch (num) {
        case 0: {
            asm volatile("mov %%cr0, %0" : "=r" (val));
            break;
        }
        case 2: {
            asm volatile("mov %%cr2, %0" : "=r" (val));
            break;
        }
        case 3: {
            asm volatile("mov %%cr3, %0" : "=r" (val));
            break;
        }
        case 4: {
            asm volatile("mov %%cr4, %0" : "=r" (val));
            break;
        }
        case 8: {
            asm volatile("mov %%cr8, %0" : "=r" (val));
            break;
        }
        default: return MathLib::Expected<uintptr_t>();
    }
    return MathLib::Expected<uintptr_t>(val);
}
bool SetControlRegister(uint8_t num, uintptr_t value) {
    switch (num) {
        case 0: {
            asm volatile("mov %0, %%cr0" : : "r" (value));
            break;
        }
        case 2: {
            asm volatile("mov %0, %%cr2" : : "r" (value));
            break;
        }
        case 3: {
            asm volatile("mov %0, %%cr3" : : "r" (value));
            break;
        }
        case 4: {
            asm volatile("mov %0, %%cr4" : : "r" (value));
            break;
        }
        case 8: {
            asm volatile("mov %0, %%cr8" : : "r" (value));
            break;
        }
        default: return false;
    }
    return true;
}

#endif