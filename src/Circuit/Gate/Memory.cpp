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

#include "Memory.hpp"

Memory::Memory(size_t size) : memory(size) {}
Memory::Memory(const MathLib::Sequence<bool>& memory) : memory(memory) {}
MathLib::Bitmap Memory::Update(const MathLib::Sequence<bool>& input) {
    const size_t size = input.GetSize();
    if (size < 2) return MathLib::Bitmap();
    size_t address = 0;
    for (size_t i = 0; i < size - 2; i++) address |= input.At(i) << i;
    if (address >= memory.GetSize()) return MathLib::Bitmap();
    if (input.At(size - 2))
        if (!memory.Set(address, input.At(size - 1))) return MathLib::Bitmap();
    MathLib::Bitmap ret = MathLib::Bitmap(1);
    ret.Fill(memory.At(address));
    return ret.AddSequence(memory) ? ret : MathLib::Bitmap();
}