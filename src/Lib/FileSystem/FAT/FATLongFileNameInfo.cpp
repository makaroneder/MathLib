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

#include "FATLongFileNameInfo.hpp"
#include "../../Typedefs.hpp"

namespace MathLib {
    FATLongFileNameInfo::FATLongFileNameInfo(void) : order(UINT8_MAX) {}
    FATLongFileNameInfo::FATLongFileNameInfo(const FATLongFileName& lfn) : order(lfn.order) {
        for (size_t i = 0; i < SizeOfArray(lfn.name1); i++) name[i] = lfn.name1[i];
        for (size_t i = 0; i < SizeOfArray(lfn.name2); i++) name[i + SizeOfArray(lfn.name1)] = lfn.name2[i];
        for (size_t i = 0; i < SizeOfArray(lfn.name3); i++) name[i + SizeOfArray(lfn.name1) + SizeOfArray(lfn.name2)] = lfn.name3[i];
    }
    bool FATLongFileNameInfo::LessThanEqual(const FATLongFileNameInfo& other) const {
        return order <= other.order;
    }
}