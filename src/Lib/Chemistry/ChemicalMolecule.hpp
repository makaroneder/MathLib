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

#ifndef MathLib_Chemistry_Molecule_H
#define MathLib_Chemistry_Molecule_H
#include "ChemicalElement.hpp"

namespace MathLib {
    struct ChemicalMolecule : Printable {
        ChemicalMolecule(void);
        ChemicalMolecule(const Sequence<ChemicalElement>& elements, size_t count);
        [[nodiscard]] Array<ChemicalElement> GetElements(void) const;
        [[nodiscard]] bool IsCompound(void) const;
        [[nodiscard]] bool IsWater(void) const;
        [[nodiscard]] bool IsMetal(void) const;
        [[nodiscard]] bool IsNonMetal(void) const;
        [[nodiscard]] bool IsAcid(void) const;
        [[nodiscard]] bool IsHydroxide(void) const;
        [[nodiscard]] bool IsOxide(void) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const ChemicalMolecule& other) const;
        [[nodiscard]] bool operator!=(const ChemicalMolecule& other) const;

        private:
        Array<ChemicalElement> elements;
        public:
        size_t count;
    };
}

#endif