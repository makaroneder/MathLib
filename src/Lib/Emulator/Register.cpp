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

#include "Register.hpp"
#include "../Host.hpp"
#include "../String.hpp"

namespace MathLib {
    Register::Register(uint64_t value) : value(value) {}
    uint32_t Register::Get32(bool upper) const {
        return value >> (upper ? 32 : 0);
    }
    uint16_t Register::Get16(bool upper) const {
        return Get32(false) >> (upper ? 16 : 0);
    }
    uint8_t Register::Get8(bool upper) const {
        return Get16(false) >> (upper ? 8 : 0);
    }
    uint8_t Register::Get4(bool upper) const {
        return Get8(false) & (0b1111 << (upper ? 4 : 0));
    }
    void Register::Set32(uint32_t val, bool upper) {
        const uint8_t shift = upper ? 32 : 0;
        value = (value & ~((uint64_t)UINT32_MAX << shift)) | (uint64_t)val << shift;
    }
    void Register::Set16(uint16_t val, bool upper) {
        const uint8_t shift = upper ? 16 : 0;
        value = (value & ~((uint64_t)UINT16_MAX << shift)) | ((uint64_t)val << shift);
    }
    void Register::Set8(uint8_t val, bool upper) {
        const uint8_t shift = upper ? 8 : 0;
        value = (value & ~((uint64_t)UINT8_MAX << shift)) | ((uint64_t)val << shift);
    }
    void Register::Clear4(bool upper) {
        Set8(Get8(false) & (0b1111 << (upper ? 0 : 4)), false);
    }
    String Register::ToString(const Sequence<char>& padding) const {
        return CollectionToString(padding) + "0x" + MathLib::ToString(value, 16);
    }
    bool Register::operator==(const Register& other) const {
        return value == other.value;
    }
    bool Register::operator!=(const Register& other) const {
        return value != other.value;
    }
}