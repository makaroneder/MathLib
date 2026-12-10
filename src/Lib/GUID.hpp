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

#ifndef MathLib_GUID_H
#define MathLib_GUID_H
#include "Interfaces/Printable.hpp"

namespace MathLib {
    struct GUID {
        uint32_t data1;
        uint16_t data2[3];
        uint16_t data3[3];
    } __attribute__((packed));
    MakeFormatter(GUID, self, padding, {
        String ret = CollectionToString(padding) + MathLib::ToString(self.data1, 16, sizeof(uint32_t) * 2) + '-';
        for (size_t i = 0; i < SizeOfArray(self.data2); i++)
            ret += MathLib::ToString(self.data2[i], 16, sizeof(uint16_t) * 2) + '-';
        for (size_t i = 0; i < SizeOfArray(self.data3); i++)
            ret += MathLib::ToString(self.data3[i], 16, sizeof(uint16_t) * 2);
        return ret;
    });
}

#endif