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

#include "Index.hpp"

Index::Index(void) : path(), positions() {}
Index::Index(const MathLib::String& path) : path(path), positions() {}
Index::Index(const MathLib::String& path, const MathLib::SingleTypePair<ssize_t>& position) : path(path), positions(MathLib::MakeArray<MathLib::SingleTypePair<ssize_t>>(position)) {}
Index::Index(const MathLib::String& path, const MathLib::Array<MathLib::SingleTypePair<ssize_t>>& positions) : path(path), positions(positions) {}
bool Index::LessThanEqual(const Index& other) const {
    return path.LessThanEqual(other.path);
}
bool Index::Save(MathLib::Writable& file) const {
    if (!(file.Puts(path) && file.Write<char>('\0') && file.Write<size_t>(positions.GetSize()))) return false;
    for (const MathLib::SingleTypePair<ssize_t>& pos : positions)
        if (!(file.Write<ssize_t>(pos.first) && file.Write<ssize_t>(pos.second))) return false;
    return true;
}
bool Index::Load(MathLib::Readable& file) {
    path = file.ReadUntil('\0');
    size_t size = 0;
    if (!file.Read<size_t>(size)) return false;
    positions = size;
    for (MathLib::SingleTypePair<ssize_t>& pos : positions)
        if (!(file.Read<ssize_t>(pos.first) && file.Read<ssize_t>(pos.second))) return false;
    return true;
}