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

#include "ISO9660PrimaryVolumeDescriptorDate.hpp"
#include "../../Host.hpp"

namespace MathLib {
    ISO9660PrimaryVolumeDescriptorDate::ISO9660PrimaryVolumeDescriptorDate(void) : year(), month(), day(), hour(), minute(), second(), hundredthsOfSecond(), timeZoneOffset(0) {}
    bool ISO9660PrimaryVolumeDescriptorDate::IsValid(void) const {
        const bool isZero = !StringToNumber(String(year, SizeOfArray(year)));
        uint8_t tmp = StringToNumber(String(month, SizeOfArray(month)));
        if (tmp > 12 || (isZero && tmp) || (!isZero && !tmp)) return false;
        tmp = StringToNumber(String(day, SizeOfArray(day)));
        if (tmp > 31 || (isZero && tmp) || (!isZero && !tmp)) return false;
        tmp = StringToNumber(String(hour, SizeOfArray(hour)));
        if (tmp > 23 || (isZero && tmp)) return false;
        tmp = StringToNumber(String(minute, SizeOfArray(minute)));
        if (tmp > 59 || (isZero && tmp)) return false;
        tmp = StringToNumber(String(second, SizeOfArray(second)));
        if (tmp > 59 || (isZero && tmp)) return false;
        tmp = StringToNumber(String(hundredthsOfSecond, SizeOfArray(hundredthsOfSecond)));
        return !(tmp > 59 || (isZero && tmp));
    }
}