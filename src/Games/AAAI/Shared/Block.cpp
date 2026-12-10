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

#include "Block.hpp"

Block::Block(void) : path(), x(SIZE_MAX), y(SIZE_MAX) {}
Block::Block(ssize_t x, ssize_t y) : path(), x(x), y(y) {}
Block::Block(const MathLib::SingleTypePair<ssize_t>& position) : path(), x(position.first), y(position.second) {}
Block::Block(const MathLib::String& path, ssize_t x, ssize_t y) : path(path), x(x), y(y) {}
bool Block::LessThanEqual(const Block& other) const {
    return x < other.x || (x == other.x && y <= other.y);
}
bool Block::Save(MathLib::Writable& file) const {
    return file.Write<ssize_t>(x) && file.Write<ssize_t>(y) && file.Puts(path) + file.Write<char>('\0');
}
bool Block::Load(MathLib::Readable& file) {
    if (!file.Read<ssize_t>(x) || !file.Read<ssize_t>(y)) return false;
    path = file.ReadUntil('\0');
    return true;
}