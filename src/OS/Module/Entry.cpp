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

#include "Task.hpp"
#include "SystemCallFileSystem.hpp"
#include <ModuleEntryData.hpp>
#include <Logger.hpp>

void Main(int argc, char** argv, MathLib::FileSystem& fs);
extern "C" void _start(const ModuleEntryData* data) {
    SystemCallFileSystem fs;
    MathLib::logger = new MathLib::File(fs, data->outputFile);
    if (!MathLib::logger) MathLib::Panic("Failed to create logger");
    // TODO: argc, argv
    Main(0, nullptr, fs);
    delete MathLib::logger;
    Exit();
}