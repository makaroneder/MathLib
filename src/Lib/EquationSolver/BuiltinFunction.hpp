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

#ifndef MathLib_EquationSolver_BuiltinFunction_H
#define MathLib_EquationSolver_BuiltinFunction_H
#include "../Interfaces/FunctionPointer.hpp"
#include "Node.hpp"

namespace MathLib {
    using BuiltinFunctionPointer = FunctionPointer<Node*, const Sequence<const Node*>&>;
    struct BuiltinFunction : Allocatable {
        String name;
        BuiltinFunctionPointer function;

        BuiltinFunction(void);
        BuiltinFunction(const Sequence<char>& n, const BuiltinFunctionPointer& func);
        [[nodiscard]] bool operator==(const BuiltinFunction& other) const;
        [[nodiscard]] bool operator!=(const BuiltinFunction& other) const;
    };
    [[nodiscard]] Array<BuiltinFunction> CreateDefaultBuiltinFunctions(void);
}

#endif