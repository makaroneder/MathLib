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

#ifndef MathLib_Executable_ELF_RelocationWithAddend_H
#define MathLib_Executable_ELF_RelocationWithAddend_H
#include "ELFRelocation.hpp"

namespace MathLib {
    struct ELFRelocationWithAddend : ELFRelocation {
        int64_t addend;

        [[nodiscard]] bool operator==(const ELFRelocationWithAddend& other) const;
        [[nodiscard]] bool operator!=(const ELFRelocationWithAddend& other) const;
    } __attribute__((packed));
    MakeFormatter(ELFRelocationWithAddend, self, padding, {
        const String padd = CollectionToString(padding);
        return "{\n"_M +
            padd + "\tAddress: 0x" + MathLib::ToString(self.address, 16) + '\n' +
            padd + "\tType: 0x" + MathLib::ToString((uint32_t)self.type, 16) + '\n' +
            padd + "\tSymbol: 0x" + MathLib::ToString(self.symbol, 16) + '\n' +
            padd + "\tAddend: " + MathLib::SignedToString(self.addend, 10) + '\n' +
        padd + '}';
    });
}

#endif