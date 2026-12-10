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

#ifndef MathLib_Emulator_Register_H
#define MathLib_Emulator_Register_H
#include "../Interfaces/Printable.hpp"

namespace MathLib {
    struct Register : Printable {
        Register(uint64_t value = 0);
        [[nodiscard]] uint32_t Get32(bool upper) const;
        [[nodiscard]] uint16_t Get16(bool upper) const;
        [[nodiscard]] uint8_t Get8(bool upper) const;
        [[nodiscard]] uint8_t Get4(bool upper) const;
        void Set32(uint32_t val, bool upper);
        void Set16(uint16_t val, bool upper);
        void Set8(uint8_t val, bool upper);
        void Clear4(bool upper);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const Register& other) const;
        [[nodiscard]] bool operator!=(const Register& other) const;

        uint64_t value;
    };
}

#endif