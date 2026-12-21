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

#include <Interfaces/Sequence/ConstantSequence.hpp>
#include <Interfaces/Sequence/SubSequence.hpp>
#include <FileSystem/FileSystem.hpp>
#include <Typedefs.hpp>
#include <Logger.hpp>
#include <Defer.hpp>
#include <cxxabi.h>

enum class State : uint8_t {
    None,
    DiscardedSections,
    Symbols,
};
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <map file>");
    MathLib::File map = fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read);
    MathLib::Array<MathLib::String> cache;
    State state;
    while (map.GetSizeLeft()) {
        const MathLib::String line = map.ReadUntil('\n');
        if (line == "Discarded input sections") {
            state = State::DiscardedSections;
            cache = MathLib::Array<MathLib::String>();
            LogString("Discarded sections:\n");
        }
        else if (line == "Linker script and memory map") {
            state = State::Symbols;
            cache = MathLib::Array<MathLib::String>();
            LogString("Used symbols:\n");
        }
        switch (state) {
            case State::DiscardedSections: {
                if (!line.StartsWith(" ."_M)) continue;
                MathLib::String str;
                for (size_t i = 2; i < line.GetSize(); i++) {
                    if (line.AtUnsafe(i) == ' ') break;
                    str += line.AtUnsafe(i);
                }
                if (cache.Contains(str)) continue;
                if (!cache.Add(str)) MathLib::Panic("Failed to add section to cache");
                LogChar('.');
                LogString(str);
                LogChar('\n');
                break;
            }
            case State::Symbols: {
                if (!line.StartsWith(MathLib::ConstantSequence<char>(' ', 16))) continue;
                if (!line.StartsWith("0x"_M, 16)) continue;
                bool skip = false;
                for (uint8_t i = 0; i < 16; i++) {
                    if (MathLib::IsHexDigit(line.At(16 + 2 + i))) continue;
                    skip = true;
                    break;
                }
                if (skip) continue;
                if (!line.StartsWith(MathLib::ConstantSequence<char>(' ', 16), 16 + 2 + 16)) continue;
                const char* const mangled = line.GetValue() + 16 + 2 + 16 + 16;
                int status = -1;
                char* const symbol = abi::__cxa_demangle(mangled, nullptr, 0, &status);
                defer(free(symbol));
                if (!status) {
                    if (cache.Contains(MathLib::MakeFunctionT<bool, MathLib::String>([symbol](MathLib::String str) -> bool {
                        return str == symbol;
                    }))) continue;
                    if (!cache.Add(symbol)) MathLib::Panic("Failed to add symbol to cache");
                    LogString(symbol);
                    LogChar('\n');
                }
                else if (status != -2) MathLib::Panic("Failed to demangle symbol");
                break;
            }
            default: break;
        }
    }
}