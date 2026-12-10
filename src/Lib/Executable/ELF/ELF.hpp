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

#ifndef MathLib_Executable_ELF_H
#define MathLib_Executable_ELF_H
#include "ELFHeader.hpp"
#include "ELFProgram.hpp"
#include "../Executable.hpp"
#include "ELFExecutable.hpp"
#include "ELFSectionHeader.hpp"
#include "ELFRelocationWithAddend.hpp"
#include "../../Interfaces/ByteDevice.hpp"

namespace MathLib {
    struct ELF : Executable, Printable {
        [[nodiscard]] bool Load(ByteDevice& byteDevice);
        [[nodiscard]] virtual ExecutableData GetCode(void) const override;
        [[nodiscard]] ELFExecutable Relocate(uintptr_t base, const Function<ELFExecutable, String>& load) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        ELFHeader header;
        Array<ELFProgram> programs;
        Array<ELFSectionHeader> sections;
    };
}

#endif