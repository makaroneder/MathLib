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

#include "ISO9660DirectoryEntryDate.hpp"

namespace MathLib {
    ISO9660DirectoryEntryDate::ISO9660DirectoryEntryDate(void) : yearSince1900(0), month(0), day(0), hour(0), minute(0), second(0), timeZoneOffset(0) {}
    bool ISO9660DirectoryEntryDate::IsValid(void) const {
        return !(
            month > 12 || !month ||
            day > 31 || !day ||
            hour > 23 ||
            minute > 59 ||
            second > 59 ||
            timeZoneOffset > 100
        );
    }
}