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
#include "Node.hpp"
#include "Defer.hpp"
#include "TokenType.hpp"
#include "BlockParserLayer.hpp"
#include "InstructionParserLayer.hpp"
#include <Compiler/Lexer/MultiLineCommentLexerRule.hpp>
#include <Compiler/Parser/UnwrapperParserLayer.hpp>
#include <Compiler/Parser/IdentityParserLayer.hpp>
#include <Compiler/Lexer/WhitespaceLexerRule.hpp>
#include <Compiler/Lexer/IdentifierLexerRule.hpp>
#include <Compiler/Lexer/SingleCharLexerRule.hpp>
#include <Compiler/Lexer/CommentLexerRule.hpp>
#include <Compiler/Lexer/StringLexerRule.hpp>
#include <Compiler/Lexer/DigitLexerRule.hpp>
#include <Interfaces/IdentityFunction.hpp>
#include <FileSystem/FileSystem.hpp>
#include <Compiler/Toolchain.hpp>
#include <Logger.hpp>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 4) MathLib::Panic("Usage: "_M + argv[0] + " <type> <input file> <output file>");
    const MathLib::IdentityFunction<MathLib::ParserNode, MathLib::ParserNode> optimizer;
    MathLib::Toolchain toolchain = MathLib::Toolchain(new MathLib::Lexer(MathLib::MakeArray<MathLib::LexerRule*>(
        new MathLib::WhitespaceLexerRule(SIZE_MAX),
        new MathLib::CommentLexerRule(SIZE_MAX),
        new MathLib::MultiLineCommentLexerRule(SIZE_MAX),
        new MathLib::StringLexerRule((size_t)TokenType::String),
        new MathLib::DigitLexerRule((size_t)TokenType::Number),
        new MathLib::SingleCharLexerRule((size_t)TokenType::Comma, ','_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::ParenthesesStart, '('_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::ParenthesesEnd, ')'_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::BracketsStart, '{'_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::BracketsEnd, '}'_M),
        new MathLib::IdentifierLexerRule((size_t)TokenType::Identifier, false)
    )), new MathLib::Parser(MathLib::MakeArray<MathLib::ParserLayer*>(
        new MathLib::UnwrapperParserLayer((size_t)TokenType::ParenthesesStart, (size_t)TokenType::ParenthesesEnd),
        new InstructionParserLayer(),
        new BlockParserLayer(),
        new MathLib::IdentityParserLayer((size_t)TokenType::Identifier, (size_t)TokenType::Identifier),
        new MathLib::IdentityParserLayer((size_t)TokenType::Number, (size_t)TokenType::Number),
        new MathLib::IdentityParserLayer((size_t)TokenType::String, (size_t)TokenType::String)
    )), optimizer);
    toolchain.LoadInput('{'_M + fs.Open(MathLib::String(argv[2]), MathLib::OpenMode::Read).ReadUntil('\0') + '}');
    const MathLib::ParserNode node = toolchain.GetNode();
    LogString(NodeToString(node, ""_M));
    LogChar('\n');
    MathLib::File output = fs.Open(MathLib::String(argv[3]), MathLib::OpenMode::Write);
    AssemblyOutput* assembly = nullptr;
    if ("nasm16"_M == argv[1]) assembly = new Nasm(Nasm::Mode::Real16);
    else if ("nasm32"_M == argv[1]) assembly = new Nasm(Nasm::Mode::Protected32);
    else if ("nasm64"_M == argv[1]) assembly = new Nasm(Nasm::Mode::Long64);
    else MathLib::Panic("Unknown type");
    defer(delete assembly);
    if (!assembly->Encode(node, output)) MathLib::Panic("Failed to compile assembly");
}