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

#include "Nasm.hpp"
#include "TokenType.hpp"

bool Nasm::Encode(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const {
    return output.Puts("bits 64\n") && EncodeInternal(node, output, ""_M);
}
bool Nasm::EncodeInternal(const MathLib::ParserNode& node, MathLib::ByteDevice& output, const MathLib::String& padding) const {
    switch ((TokenType)node.GetType()) {
        case TokenType::Block: {
            for (const MathLib::ParserNode& child : node)
                if (!EncodeInternal(child, output, padding)) return false;
            return true;
        }
        case TokenType::Instruction: {
            if (node.GetData() == "section") return (
                node.GetSize() == 2 &&
                output.Puts(padding) &&
                output.Puts("section ") &&
                WriteString(node.AtUnsafe(0), output) &&
                output.Puts('\n') &&
                EncodeInternal(node.AtUnsafe(1), output, padding + '\t')
            );
            if (node.GetData() == "label") return (
                node.GetSize() == 2 &&
                output.Puts(padding) &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts(":\n") &&
                EncodeInternal(node.AtUnsafe(1), output, padding + '\t')
            );
            if (node.GetData() == "globalLabel") return (
                node.GetSize() == 2 &&
                output.Puts(padding) &&
                output.Puts("global ") &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts('\n') &&
                output.Puts(padding) &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts(":\n") &&
                EncodeInternal(node.AtUnsafe(1), output, padding + '\t')
            );
            if (node.GetData() == "externLabel") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                output.Puts("extern ") &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts('\n')
            );
            if (node.GetData() == "externInstruction") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                WriteString(node.AtUnsafe(0), output) &&
                output.Puts('\n')
            );
            if (node.GetData() == "set64") return (
                node.GetSize() == 2 &&
                output.Puts(padding) &&
                output.Puts("mov ") &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts(", ") &&
                EncodeValue(node.AtUnsafe(1), output) &&
                output.Puts('\n')
            );
            if (node.GetData() == "jump") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                output.Puts("jmp ") &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts('\n')
            );
            if (node.GetData() == "call") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                output.Puts("call ") &&
                EncodeValue(node.AtUnsafe(0), output) &&
                output.Puts('\n')
            );
            if (node.GetData() == "return") return (
                node.IsEmpty() &&
                output.Puts(padding) &&
                output.Puts("ret\n")
            );
            return false;
        }
        default: return false;
    }
}
bool Nasm::WriteString(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const {
    if (node.GetType() != (size_t)TokenType::String || node.GetSize()) return false;
    return output.Puts(MathLib::SubString(node.GetData(), 1, node.GetData().GetSize() - 2));
}
bool Nasm::EncodeValue(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const {
    switch ((TokenType)node.GetType()) {
        case TokenType::Identifier:
        case TokenType::String:
        case TokenType::Number: return output.Puts(node.GetData());
        case TokenType::Instruction: {
            if (node.GetData() == "reg64") {
                if (node.GetSize() != 1) return false;
                if (node.AtUnsafe(0).GetType() != (size_t)TokenType::Number) return false;
                const size_t reg = MathLib::StringToNumber(node.AtUnsafe(0).GetData());
                switch (reg) {
                    case 0: return output.Puts("rax");
                    case 1: return output.Puts("rbx");
                    case 2: return output.Puts("rcx");
                    case 3: return output.Puts("rdx");
                    case 4: return output.Puts("rsi");
                    case 5: return output.Puts("rdi");
                    case 6: return output.Puts("r8");
                    case 7: return output.Puts("r9");
                    case 8: return output.Puts("r10");
                    case 9: return output.Puts("r11");
                    case 10: return output.Puts("r12");
                    case 11: return output.Puts("r13");
                    case 12: return output.Puts("r14");
                    case 13: return output.Puts("r15");
                    default: return false;
                }
            }
            return false;
        }
        default: return false;
    }
    return false;
}