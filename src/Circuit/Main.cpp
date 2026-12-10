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

#include "Circuit.hpp"
#include "Gate/Clock.hpp"
#include "Gate/Memory.hpp"
#include "Gate/Logic/ConstantGate.hpp"
#include <iostream>

void Main(int, char**, MathLib::FileSystem&) {
    Circuit circuit;
    if (!circuit.SetOutput(circuit.Add(new Memory(2), MathLib::MakeArray<CircuitConnection>(
        CircuitConnection(circuit.Add(new ConstantGate(MathLib::MakeBitmap(false)), MathLib::Array<CircuitConnection>()), 0),
        CircuitConnection(circuit.Add(new Clock(false), MathLib::Array<CircuitConnection>()), 0),
        CircuitConnection(SIZE_MAX, 0)
    )))) MathLib::Panic("Failed to create circuit");
    std::cout << "Circuit: " << circuit << std::endl;
    std::cout << MathLib::ToString<bool>(circuit.Update(MathLib::MakeBitmap(true))) << std::endl;
    std::cout << MathLib::ToString<bool>(circuit.Update(MathLib::MakeBitmap(true))) << std::endl;
    std::cout << MathLib::ToString<bool>(circuit.Update(MathLib::MakeBitmap(false))) << std::endl;
    std::cout << MathLib::ToString<bool>(circuit.Update(MathLib::MakeBitmap(false))) << std::endl;
}