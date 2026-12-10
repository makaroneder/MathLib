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

#include "Int24.hpp"
#include "../Host.hpp"

namespace MathLib {
    Int24::Int24(void) : data { 0, 0, 0, } {}
    Int24::Int24(uint32_t value) : data { (uint8_t)(value >> 16), (uint8_t)(value >> 8), (uint8_t)value } {
        if (value >> 24) Panic("Overflow");
    }
    uint32_t Int24::Get(void) const {
        return (uint32_t)data[0] << 16 | (uint16_t)data[1] << 8 | data[2];
    }
    Int24 Int24::SwapEndian(void) const {
        Int24 ret = *this;
        Swap<uint8_t>(ret.data[0], ret.data[2]);
        return ret;
    }
}