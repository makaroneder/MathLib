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

#ifndef TLS_Int24_H
#define TLS_Int24_H
#include <stdint.h>

namespace MathLib {
    struct Int24 {
        uint8_t data[3];

        Int24(void);
        Int24(uint32_t value);
        [[nodiscard]] uint32_t Get(void) const;
        [[nodiscard]] Int24 SwapEndian(void) const;
    } __attribute__((packed));
}

#endif