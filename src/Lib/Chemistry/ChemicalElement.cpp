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

#include "ChemicalElement.hpp"

namespace MathLib {
    ChemicalElement::ChemicalElement(void) : symbol(""), count(0), metal(false) {}
    ChemicalElement::ChemicalElement(const Sequence<char>& symbol, size_t count, bool metal) : symbol(CollectionToString(symbol)), count(count), metal(metal) {}
    ChemicalElement::ChemicalElement(const ChemicalElement& self, size_t count) : ChemicalElement(self.symbol, count, self.metal) {}
    String ChemicalElement::GetSymbol(void) const {
        return symbol;
    }
    size_t ChemicalElement::GetCount(void) const {
        return count;
    }
    bool ChemicalElement::IsMetal(void) const {
        return metal;
    }
    String ChemicalElement::ToString(const Sequence<char>& padding) const {
        return CollectionToString(padding) + symbol + (count == 1 ? "" : Formatter<size_t>::ToString(count));
    }
    ChemicalElement& ChemicalElement::operator*=(size_t num) {
        count *= num;
        return *this;
    }
    bool ChemicalElement::operator==(const ChemicalElement& other) const {
        return symbol == other.symbol && count == other.count;
    }
    bool ChemicalElement::operator!=(const ChemicalElement& other) const {
        return !(*this == other);
    }
}