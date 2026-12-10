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
#ifndef ControlRegisters_H
#define ControlRegisters_H
#include <Expected.hpp>

enum class ControlRegister0 : uint8_t {
    ProtectedModeEnable = 0,
    MonitorCoProcessor,
    Emulation,
    TaskSwitched,
    ExtensionType,
    NumericError,
    WriteProtect = 16,
    AlignmentMask = 18,
    NotWriteThrough = 29,
    CacheDisable,
    Paging,
};
enum class ControlRegister4 : uint8_t {
    Virtual8086ModeExtensions = 0,
    ProtectedModeVirtualInterrupts,
    TimeStampOnlyInRing0,
    DebuggingExtensions,
    PageSizeExtension,
    PhysicalAddressExtension,
    MachineCheckException,
    PageGlobalEnable,
    PerformanceMonitoringCounterEnable,
    FXSaveOSSupport,
    UnmaskedSIMDFloatExceptionsOSSupport,
    UserModeInstructionPrevention,
    VirtualMachineExtensionsEnable = 13,
    SaferModeExtensionsEnable,
    EnableFSAndGSBase = 16,
    PCIDEnable,
    XSaveEnable,
    SupervisorModeExecutionsProtectionEnable = 20,
    SupervisorModeAccessProtectionEnable,
    EnableUserModePagesProtectionKeys,
    EnableControlFlowEnforcementTechnology,
    EnableSupervisorModePagesProtectionKeys,
};
[[nodiscard]] MathLib::Expected<uintptr_t> GetControlRegister(uint8_t num);
[[nodiscard]] bool SetControlRegister(uint8_t num, uintptr_t value);

#endif
#endif