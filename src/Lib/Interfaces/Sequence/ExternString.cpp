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

#include "ExternString.hpp"

namespace MathLib {
    ExternString::ExternString(char* buffer) : buffer(buffer) {}
    bool ExternString::Add(const char&) {
        return false;
    }
    size_t ExternString::GetSize(void) const {
        if (!buffer) return 0;
        size_t i = 0;
        while (buffer[i]) i++;
        return i;
    }
    char* ExternString::GetValue(void) {
        return buffer;
    }
    const char* ExternString::GetValue(void) const {
        return buffer;
    }
    bool ExternString::Reset(void) {
        return false;
    }
}