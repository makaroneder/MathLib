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

#include "QuakePakHeader.hpp"
#include "QuakePakFileEntry.hpp"

namespace MathLib {
    QuakePakHeader::QuakePakHeader(void) : fileTablePosition(0), fileTableSize(0) {}
    QuakePakHeader::QuakePakHeader(uint32_t fileTablePosition) : fileTablePosition(fileTablePosition), fileTableSize(0) {
        MemoryCopy(expectedSignature, signature, SizeOfArray(signature));
    }
    bool QuakePakHeader::IsValid(void) const {
        return *(const uint32_t*)signature == *(const uint32_t*)expectedSignature && !(fileTableSize % sizeof(QuakePakFileEntry));
    }
}