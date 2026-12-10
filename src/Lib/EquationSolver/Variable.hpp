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

#ifndef MathLib_EquationSolver_Variable_H
#define MathLib_EquationSolver_Variable_H
#include "Node.hpp"

namespace MathLib {
    struct Variable : Allocatable {
        String name;
        String dataType;
        Node* value;
        bool constant;

        Variable(void);
        Variable(const Sequence<char>& name, const Sequence<char>& dataType, Node* value, bool constant);
        Variable(const Sequence<char>& name, const Sequence<char>& dataType, const Sequence<char>& value, bool constant);
        [[nodiscard]] bool operator==(const Variable& other) const;
        [[nodiscard]] bool operator!=(const Variable& other) const;
    };
    [[nodiscard]] Array<Variable> CreateDefaultVariables(void);
}

#endif