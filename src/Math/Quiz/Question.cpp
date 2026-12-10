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

#include "Question.hpp"
#include <EquationSolver/Tokenizer.hpp>
#include <EquationSolver/Optimizer.hpp>
#include <Host.hpp>

Question::Question(const MathLib::Sequence<char>& equation) : equation(MathLib::CollectionToString(equation)), solution(MathLib::nan) {
    MathLib::Node* root = MathLib::Tokenize(equation);
    MathLib::Optimizer optimizer = MathLib::Optimizer();
    MathLib::Node* optimizedRoot = optimizer.Optimize(root);
    delete root;
    delete optimizedRoot;
    for (MathLib::Variable& variable : optimizer.variables) {
        if (variable.name == "a") {
            solution = variable.value->ToNumber().At(0).GetReal();
            break;
        }
    }
    optimizer.Destroy();
}
bool Question::IsSolution(MathLib::num_t sol, MathLib::num_t eps) const {
    return MathLib::FloatsEqual<MathLib::num_t>(solution, sol, eps);
}
MathLib::String Question::ToString(const MathLib::Sequence<char>& padding) const {
    return MathLib::CollectionToString(padding) + equation;
}