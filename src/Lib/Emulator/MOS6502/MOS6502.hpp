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

#ifndef MathLib_Emulator_MOS6502_H
#define MathLib_Emulator_MOS6502_H
#include "../../Interfaces/Function.hpp"
#include "../StepEmulator.hpp"
#include "MOS6502Flags.hpp"

namespace MathLib {
    struct MOS6502 : StepEmulator, Printable {
        MOS6502(const Sequence<uint8_t>& memory);
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual bool Step(void) override;
        [[nodiscard]] virtual Register GetPC(void) const override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        [[nodiscard]] MathLib::Expected<uint16_t> GetInstructionOperandAddress(uint8_t addressingMode);

        template <typename T>
        [[nodiscard]] Expected<T> Fetch(void) {
            const Expected<T> ret = ReadPositioned<T>(pc);
            if (ret.HasValue()) pc += sizeof(T);
            return ret;
        }

        uint16_t pc;
        uint8_t sp;
        uint8_t a;
        uint8_t x;
        uint8_t y;
        MOS6502Flags flags;
    };
}

#endif