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
#ifndef Exception_H
#define Exception_H
#include "../InterruptDevice.hpp"

struct Exception : InterruptDevice {
    enum class Type {
        DivisionError = 0,
        DebugException,
        NonMaskableInterrupt,
        Breakpoint,
        Overflow,
        BoundRageExceeded,
        InvalidOpcode,
        DeviceNotAvailable,
        DoubleFault,
        LegacyCoprocessorSegmentOverrun,
        InvalidTSS,
        SegmentNotPresent,
        StackSegmentFault,
        GeneralProtectionFault,
        PageFault,
        X87FloatException = 16,
        AlignmentCheck,
        MachineCheck,
        SIMDFloatException,
        VirtualizationException,
        ControlProtectionException,
        HypervisorInjectionException = 28,
        VMMCommunicationException,
        SecurityException,
    };
    Exception(Type type);
    virtual ~Exception(void) override;
    virtual void OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) override;
    [[nodiscard]] virtual MathLib::String GetPanicMessage(uintptr_t error) const = 0;

    private:
    Type type;
};

#endif
#endif