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

#include "TLSRandom.hpp"

namespace MathLib {
    bool TLSRandom::operator==(const TLSRandom& other) const {
        for (uint8_t i = 0; i < sizeof(random); i++)
            if (random[i] != other.random[i]) return false;
        return true;
    }
    bool TLSRandom::operator!=(const TLSRandom& other) const {
        return !(*this == other);
    }
}