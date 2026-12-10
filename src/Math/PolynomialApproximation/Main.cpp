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

#include <Math/SystemOfLinearEquations.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem&) {
    const MathLib::SingleTypePair<MathLib::num_t> data[] = {
        MathLib::SingleTypePair<MathLib::num_t>(0, 0),
        MathLib::SingleTypePair<MathLib::num_t>(1, 1),
    };
    MathLib::SystemOfLinearEquations<MathLib::num_t> equations = MathLib::SystemOfLinearEquations<MathLib::num_t>(SizeOfArray(data));
    for (size_t y = 0; y < SizeOfArray(data); y++) {
        for (size_t x = 0; x < SizeOfArray(data); x++)
            equations.EquationAt(x, y) = MathLib::Pow(data[y].first, x);
        equations.ValueAt(y) = data[y].second;
    }
    std::cout << equations.GetMatrixSolution().Get("Failed to solve").GetTranspose() << std::endl;
}