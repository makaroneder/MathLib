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

#ifndef MathLib_Chemistry_Reaction_H
#define MathLib_Chemistry_Reaction_H
#include "ChemicalReactionElement.hpp"
#include "ChemicalMolecule.hpp"

namespace MathLib {
    struct ChemicalReaction : Printable  {
        ChemicalReaction(void);
        ChemicalReaction(const Sequence<ChemicalMolecule>& left, const Sequence<ChemicalMolecule>& right);
        [[nodiscard]] static Expected<ChemicalReaction> Create(const Sequence<ChemicalMolecule>& input);
        [[nodiscard]] Expected<ChemicalReaction> Balance(void) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const ChemicalReaction& other) const;
        [[nodiscard]] bool operator!=(const ChemicalReaction& other) const;

        private:
        [[nodiscard]] Array<ChemicalReactionElement> GetReactionElements(bool left_) const;

        Array<ChemicalMolecule> left;
        Array<ChemicalMolecule> right;
    };
}

#endif