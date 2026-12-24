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

Nasm::Nasm(Mode mode) : mode(mode) {}
bool Nasm::Encode(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const {
    return output.Puts("bits ") && output.Puts(MathLib::ToString(GetPointerSize(), 10)) + output.Puts('\n') && EncodeInternal(node, output, ""_M);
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
                WriteIdentifier(node.AtUnsafe(0), output) &&
                output.Puts(":\n") &&
                EncodeInternal(node.AtUnsafe(1), output, padding + '\t')
            );
            if (node.GetData() == "globalLabel") return (
                node.GetSize() == 2 &&
                output.Puts(padding) &&
                output.Puts("global ") &&
                WriteIdentifier(node.AtUnsafe(0), output) &&
                output.Puts('\n') &&
                output.Puts(padding) &&
                WriteIdentifier(node.AtUnsafe(0), output) &&
                output.Puts(":\n") &&
                EncodeInternal(node.AtUnsafe(1), output, padding + '\t')
            );
            if (node.GetData() == "externLabel") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                output.Puts("extern ") &&
                WriteIdentifier(node.AtUnsafe(0), output) &&
                output.Puts('\n')
            );
            if (node.GetData() == "externInstruction") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                WriteString(node.AtUnsafe(0), output) &&
                output.Puts('\n')
            );
            if (node.GetData().StartsWith("set"_M)) {
                uint8_t bits;
                if (node.GetData() == "set64") bits = 64;
                else if (node.GetData() == "set32") bits = 32;
                else if (node.GetData() == "set16") bits = 16;
                else if (node.GetData() == "set8") bits = 8;
                else if (node.GetData() == "set") bits = GetPointerSize();
                else return false;
                return (
                    node.GetSize() == 2 &&
                    output.Puts(padding) &&
                    output.Puts("mov ") &&
                    EncodeValue(node.AtUnsafe(0), output, bits) &&
                    output.Puts(", ") &&
                    EncodeValue(node.AtUnsafe(1), output, bits) &&
                    output.Puts('\n')
                );
            }
            if (node.GetData() == "jump") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                output.Puts("jmp ") &&
                EncodeValue(node.AtUnsafe(0), output, GetPointerSize()) &&
                output.Puts('\n')
            );
            if (node.GetData() == "call") return (
                node.GetSize() == 1 &&
                output.Puts(padding) &&
                output.Puts("call ") &&
                EncodeValue(node.AtUnsafe(0), output, GetPointerSize()) &&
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
uint8_t Nasm::GetPointerSize(void) const {
    switch (mode) {
        case Mode::Real16: return 16;
        case Mode::Protected32: return 32;
        case Mode::Long64: return 64;
        default: return 0;
    }
}
bool Nasm::WriteString(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const {
    if (node.GetType() != (size_t)TokenType::String || node.GetSize()) return false;
    return output.Puts(MathLib::SubString(node.GetData(), 1, node.GetData().GetSize() - 2));
}
bool Nasm::WriteIdentifier(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const {
    if (node.GetType() != (size_t)TokenType::Identifier || node.GetSize()) return false;
    return output.Puts(node.GetData());
}
bool Nasm::EncodeValue(const MathLib::ParserNode& node, MathLib::ByteDevice& output, uint8_t bits) const {
    switch ((TokenType)node.GetType()) {
        case TokenType::Identifier:
        case TokenType::String:
        case TokenType::Number: return output.Puts(node.GetData());
        case TokenType::Instruction: {
            if (node.GetData() == "reg") {
                if (node.GetSize() != 1) return false;
                if (node.AtUnsafe(0).GetType() != (size_t)TokenType::Number) return false;
                const size_t reg = MathLib::StringToNumber(node.AtUnsafe(0).GetData());
                switch (bits) {
                    case 8: {
                        switch (reg) {
                            case 0: return output.Puts("al");
                            case 1: return output.Puts("bl");
                            case 2: return output.Puts("cl");
                            case 3: return output.Puts("dl");
                            case 4: return output.Puts("sil");
                            case 5: return output.Puts("dil");
                            default: break;
                        }
                        if (mode != Mode::Long64) return false;
                        switch (reg) {
                            case 6: return output.Puts("r8b");
                            case 7: return output.Puts("r9b");
                            case 8: return output.Puts("r10b");
                            case 9: return output.Puts("r11b");
                            case 10: return output.Puts("r12b");
                            case 11: return output.Puts("r13b");
                            case 12: return output.Puts("r14b");
                            case 13: return output.Puts("r15b");
                            default: return false;
                        }
                    }
                    case 16: {
                        switch (reg) {
                            case 0: return output.Puts("ax");
                            case 1: return output.Puts("bx");
                            case 2: return output.Puts("cx");
                            case 3: return output.Puts("dx");
                            case 4: return output.Puts("si");
                            case 5: return output.Puts("di");
                            default: break;
                        }
                        if (mode != Mode::Long64) return false;
                        switch (reg) {
                            case 6: return output.Puts("r8w");
                            case 7: return output.Puts("r9w");
                            case 8: return output.Puts("r10w");
                            case 9: return output.Puts("r11w");
                            case 10: return output.Puts("r12w");
                            case 11: return output.Puts("r13w");
                            case 12: return output.Puts("r14w");
                            case 13: return output.Puts("r15w");
                            default: return false;
                        }
                    }
                    case 32: {
                        if (mode == Mode::Real16) return false;
                        switch (reg) {
                            case 0: return output.Puts("eax");
                            case 1: return output.Puts("ebx");
                            case 2: return output.Puts("ecx");
                            case 3: return output.Puts("edx");
                            case 4: return output.Puts("esi");
                            case 5: return output.Puts("edi");
                            default: break;
                        }
                        if (mode != Mode::Long64) return false;
                        switch (reg) {
                            case 6: return output.Puts("r8d");
                            case 7: return output.Puts("r9d");
                            case 8: return output.Puts("r10d");
                            case 9: return output.Puts("r11d");
                            case 10: return output.Puts("r12d");
                            case 11: return output.Puts("r13d");
                            case 12: return output.Puts("r14d");
                            case 13: return output.Puts("r15d");
                            default: return false;
                        }
                    }
                    case 64: {
                        if (mode != Mode::Long64) return false;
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
                    default: return false;
                }
            }
            return false;
        }
        default: return false;
    }
}