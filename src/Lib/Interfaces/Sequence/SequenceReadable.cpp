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

#include "SequenceReadable.hpp"

namespace MathLib {
    SequenceReadable::SequenceReadable(const Sequence<uint8_t>& sequence) : sequence(sequence), position(0) {}
    void SequenceReadable::ResetPosition(void) {
        position = 0;
    }
    size_t SequenceReadable::ReadSizedBuffer(void* buffer, size_t size) {
        uint8_t* const buffer8 = (uint8_t*)buffer;
        size = Min<size_t>(size, sequence.GetSize() - position);
        for (size_t i = 0; i < size; i++) buffer8[i] = sequence.AtUnsafe(i + position);
        position += size;
        return size;
    }
    bool SequenceReadable::Skip(size_t size) {
        if (sequence.GetSize() < position + size) return false;
        position += size;
        return true;
    }
}