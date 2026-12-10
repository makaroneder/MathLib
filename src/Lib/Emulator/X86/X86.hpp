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

#ifndef MathLib_Emulator_X86_H
#define MathLib_Emulator_X86_H
#include "../StepEmulator.hpp"
#include "X86Opcode.hpp"
#include "X86State.hpp"

namespace MathLib {
    struct X86 : StepEmulator, Printable {
        X86(const Sequence<uint8_t>& memory);
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual bool Step(void) override;
        [[nodiscard]] virtual Register GetPC(void) const override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        X86State state;

        void Interrupt(uint8_t index);
        void UpdateFlags(uint64_t val, uint64_t a, uint64_t b);
        [[nodiscard]] uint64_t ToLinear(uint64_t segment, uint64_t offset);
        template <typename T>
        [[nodiscard]] Expected<T> Fetch(void) {
            const Expected<T> ret = ReadPositioned<T>(ToLinear(state.cs.value, state.ip.value));
            if (ret.HasValue()) state.ip.value += sizeof(T);
            return ret;
        }
        template <typename T>
        [[nodiscard]] bool Push(T value) {
            state.sp.value -= sizeof(T);
            return WritePositioned<T>(value, ToLinear(state.ss.value, state.sp.value));
        }
        template <typename T>
        [[nodiscard]] Expected<T> Pop(void) {
            const Expected<T> ret = ReadPositioned<T>(ToLinear(state.ss.value, state.sp.value));
            if (ret.HasValue()) state.sp.value += sizeof(T);
            return ret;
        }
        [[nodiscard]] Register* GetRegister(uint8_t code);
    };
}

#endif