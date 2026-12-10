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

#include "Action.hpp"

Action::Action(void) : prefix(), type(Type::Ignore) {}
Action::Action(Type type, const MathLib::Sequence<char>& prefix) : prefix(MathLib::CollectionToString(prefix)), type(type) {}
MathLib::String Action::ToString(const MathLib::Sequence<char>& padding) const {
    MathLib::String ret = MathLib::CollectionToString(padding) + '[';
    switch (type) {
        case Type::Ignore: {
            ret += "Ignore";
            break;
        }
        case Type::Scrape: {
            ret += "Scrape";
            break;
        }
        case Type::Save: {
            ret += "Save";
            break;
        }
        case Type::IgnoreException: {
            ret += "IgnoreException";
            break;
        }
        default: break;
    }
    return ret + "] " + prefix;
}
bool Action::LessThanEqual(const Action& other) const {
    return prefix.GetSize() <= other.prefix.GetSize();
}