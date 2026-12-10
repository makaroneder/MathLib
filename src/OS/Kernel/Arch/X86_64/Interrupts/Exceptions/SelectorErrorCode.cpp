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
#include "SelectorErrorCode.hpp"
#include <String.hpp>

MathLib::String SelectorErrorCode::ToString(const MathLib::Sequence<char>& padding) const {
    MathLib::String ret = MathLib::CollectionToString(padding) + (external ? "External" : "Internal") + '\n' + padding;
    switch ((Table)table) {
        case Table::GDT: {
            ret += "GDT";
            break;
        }
        case Table::IDT1:
        case Table::IDT2: {
            ret += "IDT";
            break;
        }
        case Table::LDT: {
            ret += "LDT";
            break;
        }
    }
    return ret + padding + "\nIndex: 0x" + MathLib::ToString(index, 16);
}

#endif