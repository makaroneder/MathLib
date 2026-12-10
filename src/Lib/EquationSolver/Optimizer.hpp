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

#ifndef MathLib_EquationSolver_Optimizer_H
#define MathLib_EquationSolver_Optimizer_H
#include "BuiltinFunction.hpp"
#include "FunctionNode.hpp"

namespace MathLib {
    struct Optimizer : Allocatable {
        Array<BuiltinFunction> builtinFunctions;
        Array<FunctionNode> functions;
        Array<Variable> variables;
        bool runtime;

        Optimizer(const Sequence<BuiltinFunction>& builtinFuncs = Array<BuiltinFunction>(), const Sequence<FunctionNode>& funcs = Array<FunctionNode>(), const Sequence<Variable>& vars = Array<Variable>());
        Optimizer(Optimizer* parent);
        Optimizer Recreate(void) const;
        void Destroy(void);
        [[nodiscard]] FunctionNode GetFunction(const Sequence<char>& name) const;
        [[nodiscard]] Node* Optimize(const Node* node);
        [[nodiscard]] bool operator==(const Optimizer& other) const;
        [[nodiscard]] bool operator!=(const Optimizer& other) const;

        private:
        Optimizer* parent;

        [[nodiscard]] BuiltinFunction* GetBuiltinFunctionInternal(const Sequence<char>& name);
        [[nodiscard]] FunctionNode* GetFunctionInternal(const Sequence<char>& name);
        [[nodiscard]] Variable* GetVariableInternal(const Sequence<char>& name);
        [[nodiscard]] Node* OptimizeComparison(const Node* node, const Sequence<Node::Type>& validTypes, Node::Type defaultType);
        [[nodiscard]] Node* OptimizeProgram(const Node* node);
        [[nodiscard]] Node* OptimizeComma(const Node* node);
        [[nodiscard]] Node* OptimizeVariable(const Node* node);
        [[nodiscard]] Node* OptimizeFunction(const Node* node);
        [[nodiscard]] Node* OptimizeInternal(const Node* node);
    };
}

#endif