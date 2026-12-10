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

#ifndef Arch_H
#define Arch_H
#include <ModuleEntryData.hpp>
#include <Typedefs.hpp>

[[nodiscard]] bool InitArch(uintptr_t signature, void* info);
[[noreturn]] void ArchPanic(void);
[[noreturn]] void ShutdownArch(void);
void ArchSetInterrupts(bool value);
[[nodiscard]] size_t ArchAddTask(uintptr_t address, const ModuleEntryData* data);
[[nodiscard]] bool ArchRemoveTask(size_t task);
[[nodiscard]] size_t ArchGetCurrentTask(void);
[[nodiscard]] MathLib::num_t ArchInversedTan2(MathLib::num_t y, MathLib::num_t x);
[[nodiscard]] MathLib::num_t GenericInversedTan2(MathLib::num_t y, MathLib::num_t x);
[[nodiscard]] MathLib::num_t ArchExp(MathLib::num_t x);
[[nodiscard]] MathLib::num_t GenericExp(MathLib::num_t x);

#endif