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

#include "Target.hpp"

Target::Target(const MathLib::Sequence<char>& name, const MathLib::Sequence<char>& deps, const MathLib::Sequence<char>& command, bool phony) : name(MathLib::CollectionToString(name)), deps(MathLib::CollectionToString(deps)), command(MathLib::CollectionToString(command)), phony(phony) {}
MathLib::String Target::ToString(const MathLib::Sequence<char>& padding) const {
    return MathLib::CollectionToString(padding) + name + ": " + deps + " => " + command;
}
bool Target::operator==(const Target& other) const {
    return phony == other.phony && name == other.name && deps == other.deps && command == other.command;
}
bool Target::operator!=(const Target& other) const {
    return !(*this == other);
}