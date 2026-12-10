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

#include "XZFlags.hpp"

namespace MathLib {
    XZFlags::XZFlags(void) : flags1(0), checkType((uint8_t)CheckType::None), flags2(0) {}
    XZFlags::XZFlags(CheckType type) : flags1(0), checkType((uint8_t)type), flags2(0) {}
    uint8_t XZFlags::GetSizeOfCheck(CheckType type) {
        switch ((uint8_t)type) {
            case 0: return 0;
            case 1 ... 3: return 4;
            case 4 ... 6: return 8;
            case 7 ... 9: return 16;
            case 10 ... 12: return 32;
            case 13 ... 15: return 64;
            default: return UINT8_MAX;
        }
    }
    ExternArray<uint8_t> XZFlags::GetFlags(void) const {
        return ExternArray<uint8_t>((uint8_t*)&flags1, sizeof(uint16_t));
    }
    bool XZFlags::operator==(const XZFlags& other) const {
        return flags1 == other.flags1 && checkType == other.checkType && flags2 == other.flags2;
    }
    bool XZFlags::operator!=(const XZFlags& other) const {
        return !(*this == other);
    }
}