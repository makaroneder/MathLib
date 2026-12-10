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

#include "ACPITable.hpp"

namespace MathLib {
    bool ACPITable::CheckSignature(const char* expectedSignature) const {
        for (uint8_t i = 0; i < 4; i++)
            if (signature[i] != expectedSignature[i]) return false;
        return true;
    }
    bool ACPITable::IsValid(void) const {
        if (length < sizeof(ACPITable)) return false;
        uint8_t sum = 0;
        const uint8_t* self8 = (const uint8_t*)this;
        for (uint32_t i = 0; i < length; i++) sum += self8[i];
        return !sum;
    }
    uint32_t ACPITable::GetSize(void) const {
        return length - sizeof(ACPITable);
    }
}