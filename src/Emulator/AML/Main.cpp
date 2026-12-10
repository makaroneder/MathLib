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

#include <FileSystem/FileSystem.hpp>
#include <Emulator/AML/AML.hpp>
#include <Logger.hpp>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <input file>");
    MathLib::File file = fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read);
    const size_t size = file.GetSize();
    uint8_t memory[size];
    if (!file.ReadBuffer(memory, size)) MathLib::Panic("Failed to read input file");
    MathLib::AML aml = MathLib::AML((const MathLib::DSDT*)memory);
    if (!aml.Run()) MathLib::Panic("Failed to update emulator");
    LogString(aml.GetRoot().ToString());
    LogChar('\n');
}