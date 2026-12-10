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
#include "MSR.hpp"
#include <CPU/CPUID.hpp>
#include <Emulator/Register.hpp>

bool hasMSR = false;
bool HasMSR(void) {
    if (hasMSR) return hasMSR;
    uintptr_t d;
    MathLib::CPUID(0x1, nullptr, nullptr, nullptr, &d);
    if (d & (1 << (uint8_t)MathLib::CPUIDBits::D1MSR)) hasMSR = true;
    return hasMSR;
}
MathLib::Expected<uint64_t> GetMSR(uint32_t msr) {
    if (!HasMSR()) return MathLib::Expected<uint64_t>();
    uint32_t low = 0;
    uint32_t high = 0;
    asm volatile("rdmsr" : "=a"(low), "=d"(high) : "c"(msr));
    MathLib::Register tmp;
    tmp.Set32(low, false);
    tmp.Set32(high, true);
    return MathLib::Expected<uint64_t>(tmp.value);
}
bool SetMSR(uint32_t msr, uint64_t value) {
    if (!HasMSR()) return false;
    const MathLib::Register tmp = MathLib::Register(value);
    asm volatile("wrmsr" : : "a"(tmp.Get32(false)), "d"(tmp.Get32(true)), "c"(msr));
    return true;
}

#endif