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

#include "SDL2WindowManager.hpp"
#include <Libc/HostFileSystem.hpp>
#include <Libc/HostLogger.hpp>
#include <CPU/FPU/FPU.hpp>
#include <Logger.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int argc, char** argv, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager);
int main(int argc, char** argv) {
    try {
        MathLib::logger = new MathLib::HostLogger(std::cout);
        if (!MathLib::logger) MathLib::Panic("Failed to create logger");
        defer(delete MathLib::logger);
        MathLib::HostFileSystem fs;
        SDL2WindowManager windowManager;
        Main(argc, argv, fs, windowManager);
        return EXIT_SUCCESS;
    }
    catch (const std::exception& exception) {
        std::cerr << exception.what() << std::endl;
        return EXIT_FAILURE;
    }
}