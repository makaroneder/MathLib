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

#ifndef Sequent_H
#define Sequent_H
#include "Formula.hpp"
#include <Graph/Tree.hpp>

struct Sequent;
struct Sequent : MathLib::Comparable<Sequent>, MathLib::Printable {
    MathLib::Array<Formula> left;
    MathLib::Array<Formula> right;

    Sequent(void);
    Sequent(const MathLib::Sequence<Formula>& left, const MathLib::Sequence<Formula>& right);
    [[nodiscard]] MathLib::Array<Sequent> Simplify(void) const;
    [[nodiscard]] MathLib::Tree<Sequent> Prove(void) const;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] virtual bool Equals(const Sequent& other) const override;

    private:
    [[nodiscard]] bool ProveInternal(MathLib::Tree<Sequent>& tree) const;
};
namespace MathLib {
    MakeFormatter(Sequent, self, padding, { return self.ToString(padding); });
}

#endif