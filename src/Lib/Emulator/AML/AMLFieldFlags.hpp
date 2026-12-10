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

#ifndef MathLib_Emulator_AML_FieldFlags_H
#define MathLib_Emulator_AML_FieldFlags_H
#include <stdint.h>

namespace MathLib {
    union AMLFieldFlags {
        enum class AccessType {
            Any = 0,
            Byte,
            Word,
            DWord,
            QWord,
            Buffer,
        };
        enum class UpdateRule {
            Preserve = 0,
            FillWith1,
            FillWith0,
        };
        uint8_t value;
        struct {
            uint8_t accessType : 4;
            bool lock : 1;
            uint8_t updateRule : 2;
            bool reserved : 1;
        } __attribute__((packed));

        AMLFieldFlags(uint8_t value = 0);
        [[nodiscard]] bool operator==(const AMLFieldFlags& other) const;
        [[nodiscard]] bool operator!=(const AMLFieldFlags& other) const;
    } __attribute__((packed));
}

#endif