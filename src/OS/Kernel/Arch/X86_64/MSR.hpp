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
#ifndef MSR_H
#define MSR_H
#include <Expected.hpp>

enum class EFER : uint8_t {
    SystemCallExtensions = 0,
    LongModeEnable = 8,
    LongModeActive = 10,
    NoExecuteEnable,
    SecureVirtualMachineEnable,
    LongModeSegmentLimitEnable,
    FastFXSave,
    TranslationCacheExtension,
};
[[nodiscard]] bool HasMSR(void);
[[nodiscard]] MathLib::Expected<uint64_t> GetMSR(uint32_t msr);
[[nodiscard]] bool SetMSR(uint32_t msr, uint64_t value);

#endif
#endif