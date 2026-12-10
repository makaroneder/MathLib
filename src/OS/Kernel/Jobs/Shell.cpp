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

#include "Shell.hpp"
#include "../VFS.hpp"
#include "../TextUI.hpp"
#include "../Memory.hpp"
#include "../Arch/Arch.hpp"
#include "../DateKeeper.hpp"
#include "../KernelRenderer.hpp"

void ShellTask(const ModuleEntryData*) {
    MathLib::String command = "";
    if (!textUI->Clear() || !textUI->Puts("> ")) MathLib::Panic("Shell error");
    // TODO: Split output of commands so we can read it if it's too long
    // TODO: Add option to chain commands
    while (true) {
        const MathLib::Event event = renderer->GetEvent();
        if (event.type != MathLib::Event::Type::KeyPressed || !event.pressed) continue;
        if (event.key == '\b') {
            if (command.IsEmpty()) continue;
            if (!textUI->Write<char>('\b')) MathLib::Panic("Shell error");
            command = MathLib::SubString(command, 0, command.GetSize() - 1);
            continue;
        }
        if (event.key == '\n') {
            if (!textUI->Write<char>('\n')) MathLib::Panic("Shell error");
            const MathLib::Array<MathLib::String> args = Split(command, " "_M, false);
            if (!args.IsEmpty() && !command.IsEmpty()) {
                MathLib::String output;
                if (args.At(0) == "echo") {
                    for (size_t i = 1; i < args.GetSize(); i++) output += args.At(i) + ' ';
                    output += '\n';
                }
                else if (args.At(0) == "clear") {
                    if (!textUI->Clear()) MathLib::Panic("Shell error");
                }
                else if (args.At(0) == "exit") ShutdownArch();
                else if (args.At(0) == "ls") {
                    if (!vfs.ListFiles(textUI, args.GetSize() > 1 ? args.At(1) : "", args.GetSize() > 2 ? MathLib::StringToNumber(args.At(2)) : 0)) MathLib::Panic("Shell error");
                }
                else if (args.At(0) == "read") output = args.GetSize() < 2 ? "Usage: read <path>\n" : vfs.Open(args.At(1), MathLib::OpenMode::Read).ReadUntil('\0') + '\n';
                else if (args.At(0) == "date") output = dateKeeper->GetDate().ToString() + '\n';
                else if (args.At(0) == "info") output = "Creation year: "_M + MathLib::ToString(MathLib::Date::currentYear, 10) + '\n';
                else if (args.At(0) == "memory") output = ReportFreeMemory();
                else if (args.At(0) == "dumpMemory") {
                    if (args.GetSize() < 3) output = "Usage: dumpMemory <address> <size> [line size]\n";
                    else {
                        const uintptr_t addr = MathLib::StringToNumber(args.At(1));
                        const size_t size = MathLib::StringToNumber(args.At(2));
                        const size_t lineSize = args.GetSize() < 4 ? 8 : MathLib::StringToNumber(args.At(3));
                        output = MathLib::DumpMemory(addr, size, lineSize, true) + '\n';
                    }
                }
                else if (args.At(0) == "dumpFile") {
                    if (args.GetSize() < 2) output = "Usage: dumpFile <path> [line size]\n";
                    else {
                        MathLib::File file = vfs.Open(args.At(1), MathLib::OpenMode::Read);
                        const size_t size = file.GetSize();
                        uint8_t buff[size];
                        if (!file.ReadBuffer(buff, size)) output = "Failed to read file\n";
                        const size_t lineSize = args.GetSize() < 3 ? 8 : MathLib::StringToNumber(args.At(2));
                        output = MathLib::DumpMemory((uintptr_t)buff, size, lineSize, true) + '\n';
                    }
                }
                else output = "Unknown command: '"_M + args.At(0) + "'\n";
                if (!textUI->Puts(output)) MathLib::Panic("Shell error");
            }
            command = "";
            if (!textUI->Puts("> ")) MathLib::Panic("Shell error");
        }
        else {
            if (!textUI->Write<char>(event.key)) MathLib::Panic("Shell error");
            command += event.key;
        }
    }
}