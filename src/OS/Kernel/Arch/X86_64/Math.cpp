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
#include "../Arch.hpp"
#include <Expected.hpp>
#include <CPU/CPUID.hpp>
#include <CPU/FPU/FPU.hpp>

uint8_t fxsaveRegion[512] __attribute__((aligned(16)));
bool InitMath(void) {
    uintptr_t c;
    uintptr_t d;
    uintptr_t b;
    MathLib::CPUID(0x1, nullptr, &b, &c, &d);
    bool sseEnabled = false;
    if (d & (1 << (uint8_t)MathLib::CPUIDBits::D1FPU)) {
        const MathLib::Expected<uintptr_t> tmp = GetControlRegister(0);
        if (!tmp.HasValue() || !SetControlRegister(0, tmp.Get() & ~((1 << (uint8_t)ControlRegister0::Emulation) | (1 << (uint8_t)ControlRegister0::TaskSwitched)))) return false;
        asm volatile("fninit");
    }
    else {
        const MathLib::Expected<uintptr_t> tmp = GetControlRegister(0);
        if (!tmp.HasValue() || !SetControlRegister(0, tmp.Get() | (1 << (uint8_t)ControlRegister0::Emulation) | (1 << (uint8_t)ControlRegister0::TaskSwitched))) return false;
    }
    MathLib::waitForFPU = false;
    MathLib::CheckFPU();
    if (d & (1 << (uint8_t)MathLib::CPUIDBits::D1FXSR)) {
        asm volatile("fxsave %0" :: "m"(fxsaveRegion));
        if (d & (1 << (uint8_t)MathLib::CPUIDBits::D1SSE)) {
            MathLib::Expected<uintptr_t> tmp = GetControlRegister(0);
            if (!tmp.HasValue() || !SetControlRegister(0, (tmp.Get() & ~(1 << (uint8_t)ControlRegister0::Emulation)) | (1 << (uint8_t)ControlRegister0::MonitorCoProcessor))) return false;
            tmp = GetControlRegister(4);
            if (!tmp.HasValue() || !SetControlRegister(4, tmp.Get() | (1 << (uint8_t)ControlRegister4::FXSaveOSSupport) | (1 << (uint8_t)ControlRegister4::UnmaskedSIMDFloatExceptionsOSSupport))) return false;
            sseEnabled = true;
        }
    }
    if (c & (1 << (uint8_t)MathLib::CPUIDBits::C1XSave)) {
        const MathLib::Expected<uintptr_t> tmp = GetControlRegister(4);
        if (!tmp.HasValue() || !SetControlRegister(4, tmp.Get() | (1 << (uint8_t)ControlRegister4::XSaveEnable))) return false;
        if (sseEnabled && c & (1 << (uint8_t)MathLib::CPUIDBits::C1AVX)) asm volatile (
            "xor %%rcx, %%rcx\n"
            "xgetbv\n"
            "or $0b111, %%eax\n"
            "xsetbv" ::: "rax", "rcx", "rdx"
        );
    }
    return true;
}
MathLib::num_t ArchInversedTan2(MathLib::num_t y, MathLib::num_t x) {
    if (MathLib::fpu) {
        MathLib::num_t ret;
        asm volatile (
            "fldt %2\n"
            "fldt %1\n"
            "fpatan\n"
            "fstpt %0" : "=m"(ret) : "m"(x), "m"(y) : "st"
        );
        return ret;
    }
    else return GenericInversedTan2(y, x);
}
MathLib::num_t ArchExp(MathLib::num_t x) {
    // TODO:
    return GenericExp(x);
}

#endif