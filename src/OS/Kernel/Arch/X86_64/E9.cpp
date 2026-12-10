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

#ifdef __x86_64__
#include "E9.hpp"
#include "IO.hpp"

bool E9::IsPresent(void) {
    return ReadPort<uint8_t>(0xe9) == 0xe9;
}
size_t E9::WriteSizedBuffer(const void* buffer, size_t size) {
    uint8_t* buff8 = (uint8_t*)buffer;
    for (size_t i = 0; i < size; i++) WritePort<uint8_t>(0xe9, buff8[i]);
    return size;
}

#endif