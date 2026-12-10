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

#ifndef MathLib_Emulator_Step_H
#define MathLib_Emulator_Step_H
#include "Emulator.hpp"
#include "Register.hpp"

namespace MathLib {
    struct StepEmulator : Emulator {
        StepEmulator(const Sequence<uint8_t>& memory);
        [[nodiscard]] virtual bool Run(void) override;
        [[nodiscard]] virtual bool Step(void) = 0;
        [[nodiscard]] virtual Register GetPC(void) const = 0;
    };
}

#endif