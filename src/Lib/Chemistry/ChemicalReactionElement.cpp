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

#include "ChemicalReactionElement.hpp"

namespace MathLib {
    ChemicalReactionElement::ChemicalReactionElement(void) {}
    ChemicalReactionElement::ChemicalReactionElement(const Sequence<char>& symbol, size_t size) : coefficients(Matrix<ssize_t>(size, 1)), symbol(CollectionToString(symbol)) {}
    void ChemicalReactionElement::SetCount(const Sequence<size_t>& counts, size_t start) {
        for (size_t i = 0; i < coefficients.GetWidth(); i++) coefficients.At(i, 0) *= counts.At(i + start);
    }
    size_t ChemicalReactionElement::GetCoefficients(void) const {
        size_t ret = 0;
        for (size_t i = 0; i < coefficients.GetWidth(); i++) ret += coefficients.At(i, 0);
        return ret;
    }
    String ChemicalReactionElement::GetSymbol(void) const {
        return symbol;
    }
    String ChemicalReactionElement::ToString(const Sequence<char>& padding) const {
        return CollectionToString(padding) + symbol + ": " + coefficients.ToString();
    }
    bool ChemicalReactionElement::operator==(const ChemicalReactionElement& other) const {
        return coefficients == other.coefficients && symbol == other.symbol;
    }
    bool ChemicalReactionElement::operator!=(const ChemicalReactionElement& other) const {
        return !(*this == other);
    }
}