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

#include "CommandLine.hpp"
#include "String.hpp"

namespace MathLib {
    CommandLine::CommandLine(size_t argc, const char** argv) {
        String prevName = "";
        for (size_t i = 1; i < argc; i++) {
            const String arg = argv[i];
            if (arg.At(0) == '-') {
                if (prevName.GetSize() && !entries.Add(CommandLineEntry(prevName, ""_M))) Panic("Failed to add command line entry");
                prevName = SubString(arg, 1, arg.GetSize() - 1);
            }
            else if (prevName.GetSize()) {
                if (!entries.Add(CommandLineEntry(prevName, arg))) Panic("Failed to add command line entry");
                prevName = "";
            }
            else Panic("Unknown command line entry: '"_M + arg + '\'');
        }
    }
    Expected<String> CommandLine::GetEntry(const Sequence<char>& name) const {
        for (const CommandLineEntry& entry : entries)
            if (entry.name == name) return entry.value;
        return Expected<String>();
    }
}