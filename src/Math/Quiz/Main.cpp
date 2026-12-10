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
#include <EquationSolver/Preprocesor.hpp>
#include <Host.hpp>
#include <iostream>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <input files>");
    const size_t retryCount = 3;
    MathLib::num_t solved = 0;
    bool running = true;
    for (int i = 1; i < argc && running; i++) {
        const Question question = Question(MathLib::Preproces(fs, MathLib::String(argv[i])));
        std::cout << question;
        for (size_t j = 0; j < retryCount && running; j++) {
            std::cout << "> ";
            std::string tmp;
            std::cin >> tmp;
            if (tmp == "exit") running = false;
            else if (question.IsSolution(MathLib::StringToNumber(MathLib::String(tmp)), 0.01)) {
                solved++;
                break;
            }
            else std::cout << "Invalid answer\n";
        }
    }
    if (argc != 1) std::cout << "You solved " << (solved / (argc - 1) * 100) << "% of equations (" << solved << "/" << (argc - 1) << ")\n" << std::flush;
}