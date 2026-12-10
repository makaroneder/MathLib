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

#include "Emulator.hpp"

namespace MathLib {
    Emulator::Emulator(void) {}
    Emulator::Emulator(const Sequence<uint8_t>& memory) : memory(CollectionToArray<uint8_t>(memory)) {}
    size_t Emulator::GetSize(void) const {
        return memory.GetSize();
    }
    size_t Emulator::ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) {
        const size_t s = position + size > GetSize() ? GetSize() - position : size;
        uint8_t* buff8 = (uint8_t*)buffer;
        for (size_t i = 0; i < s; i++) buff8[i] = memory.At(position + i);
        return s;
    }
    size_t Emulator::WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) {
        const size_t s = position + size > GetSize() ? GetSize() - position : size;
        const uint8_t* buff8 = (const uint8_t*)buffer;
        for (size_t i = 0; i < s; i++) memory.At(position + i) = buff8[i];
        return s;
    }
}