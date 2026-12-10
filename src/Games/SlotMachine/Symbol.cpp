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

#include "Symbol.hpp"

Symbol::Symbol(MathLib::FileSystem& fileSystem, const MathLib::Sequence<char>& path, const MathLib::Sequence<char>& name, const MathLib::Sequence<size_t>& multiplier) : MathLib::WavefrontObject<MathLib::num_t>(MathLib::CreateVector<MathLib::num_t>(0, 0, 0)), name(MathLib::CollectionToString(name)), multiplier(MathLib::CollectionToArray<size_t>(multiplier)) {
    if (!LoadFromPath(fileSystem, path)) MathLib::Panic("Failed to load wavefront object");
}
bool Symbol::operator==(const Symbol& other) const {
    return name == other.name;
}