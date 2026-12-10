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

#ifndef MathLib_Emulator_X86_State_H
#define MathLib_Emulator_X86_State_H
#include "../Register.hpp"
#include "X86Flags.hpp"

namespace MathLib {
    struct X86State : Printable {
        X86Flags flags;
        Register ip;
        Register cs;
        Register ds;
        Register es;
        Register fs;
        Register gs;
        Register ss;
        Register a;
        Register b;
        Register c;
        Register d;
        Register si;
        Register di;
        Register sp;
        Register bp;
        Register r8;
        Register r9;
        Register r10;
        Register r11;
        Register r12;
        Register r13;
        Register r14;
        Register r15;

        X86State(X86Flags flags, Register ip);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
    };
}

#endif