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

#ifndef MathLib_Emulator_AML_Opcode_H
#define MathLib_Emulator_AML_Opcode_H
#include <stdint.h>

namespace MathLib {
    enum class AMLOpcode : uint16_t {
        NullName = 0x00,
        Zero = NullName,
        One,
        Name = 0x08,
        Byte = 0x0a,
        Word,
        DWord,
        String,
        QWord,
        Scope = 0x10,
        Buffer,
        Package,
        DualNamePrefix = 0x2e,
        MultiNamePrefix,
        Extension = 0x5b,
        Ones = 0xff,
        OperationRegion = 0x5b80,
        Field,
        Device,
    };
}

#endif