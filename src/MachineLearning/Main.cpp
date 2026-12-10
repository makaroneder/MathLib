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

#define DefaultML 2
#if DefaultML == 0
#include "Adder.hpp"
#elif DefaultML == 1
#include "LogicGates.hpp"
#elif DefaultML == 2
#include "Multiplier.hpp"
#endif
#include <iostream>
#include <unistd.h>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    #ifdef Debug
    const MathLib::num_t start = MathLib::GetTime();
    const size_t printStatements = 10;
    #else
    srand(time(nullptr));
    #endif
    if (argc < 3) MathLib::Panic("Usage: "_M + argv[0] + " <file> <iteration count>");
    const size_t limit = (size_t)MathLib::StringToNumber(MathLib::String(argv[2]));
    NeuralNetworkState<MathLib::num_t> state;
    if (access(argv[1], F_OK) == -1) {
        state = GetDefaultState();
        state.neuralNetwork.Random(0, 1);
    }
    else if (!state.LoadFromPath(fs, MathLib::String(argv[1]))) MathLib::Panic("Failed to load neural network");
    #ifdef Debug
    std::cout << "Start data:\n";
    std::cout << "Cost = " << state.Cost() << std::endl;
    std::cout << "Neural network:\n" << state.neuralNetwork << std::endl;
    #endif
    for (size_t i = 0; i < limit; i++) {
        #ifdef UseFiniteDiff
        const MathLib::NeuralNetwork<MathLib::num_t> diff = state.FiniteDiff();
        #else
        const MathLib::NeuralNetwork<MathLib::num_t> diff = state.Backprop().Get("Backprop algorithm failed");
        #endif
        state.Learn(diff);
        #ifdef Debug
        if (!(i % (limit / printStatements))) {
            std::cout << i << ":\n";
            std::cout << "Cost = " << state.Cost() << std::endl;
            std::cout << "Neural network:\n" << state.neuralNetwork << std::endl;
            std::cout << "Diff:\n" << diff << std::endl;
        }
        #endif
    }
    #ifdef Debug
    std::cout << "End data:\n";
    std::cout << "Cost = " << state.Cost() << std::endl;
    std::cout << "Neural network:\n" << state.neuralNetwork << std::endl;
    #endif
    std::cout << StateToString(state) << std::endl;
    if (!state.SaveFromPath(fs, MathLib::String(argv[1]))) MathLib::Panic("Failed to save neural network");
    #ifdef Debug
    std::cout << "Time: " << MathLib::GetTime() - start << " second(s)" << std::endl;
    #endif
}