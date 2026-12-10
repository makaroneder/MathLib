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

#include "Context.hpp"
#include <Compiler/Parser/RightBinaryParserLayer.hpp>
#include <Compiler/Parser/LeftBinaryParserLayer.hpp>
#include <Compiler/Parser/UnwrapperParserLayer.hpp>
#include <Compiler/Parser/IdentityParserLayer.hpp>
#include <Compiler/Lexer/StringMatchLexerRule.hpp>
#include <Compiler/Lexer/IdentifierLexerRule.hpp>
#include <Compiler/Lexer/SingleCharLexerRule.hpp>
#include <Compiler/Lexer/WhitespaceLexerRule.hpp>
#include <Interfaces/IdentityFunction.hpp>
#include <FileSystem/FileSystem.hpp>
#include <Compiler/Toolchain.hpp>
#include <Logger.hpp>

enum class TokenType : uint8_t {
    ParenthesesStart,
    ParenthesesEnd,
    Variable,
    Comma,
    Assignment,
    TypeDeclaration,
    Abstraction,
    Application,
};
[[nodiscard]] Term NodeToTerm(const MathLib::ParserNode& node) {
    switch ((TokenType)node.GetType()) {
        case TokenType::Variable: return Term(node.GetData());
        case TokenType::Comma:
        case TokenType::Assignment:
        case TokenType::TypeDeclaration:
        case TokenType::Abstraction:
        case TokenType::Application: {
            Term::Type type = Term::Type::None;
            switch ((TokenType)node.GetType()) {
                case TokenType::Comma: {
                    type = Term::Type::Comma;
                    break;
                }
                case TokenType::Assignment: {
                    type = Term::Type::Assignment;
                    break;
                }
                case TokenType::TypeDeclaration: {
                    type = Term::Type::TypeDeclaration;
                    break;
                }
                case TokenType::Abstraction: {
                    type = node.GetData() == "->" ? Term::Type::Abstraction : Term::Type::TypeAbstraction;
                    break;
                }
                case TokenType::Application: {
                    type = node.GetData() == "." ? Term::Type::Application : Term::Type::TypeApplication;
                    break;
                }
                default: break;
            }
            return Term(type, NodeToTerm(node.At(0)), NodeToTerm(node.At(1)));
        }
        default: return Term();
    }
}
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <input file>");
    const MathLib::IdentityFunction<MathLib::ParserNode, MathLib::ParserNode> optimizer;
    MathLib::Toolchain toolchain = MathLib::Toolchain(new MathLib::Lexer(MathLib::MakeArray<MathLib::LexerRule*>(
        new MathLib::WhitespaceLexerRule(SIZE_MAX),
        new MathLib::SingleCharLexerRule((size_t)TokenType::ParenthesesStart, '('_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::ParenthesesEnd, ')'_M),
        new MathLib::IdentifierLexerRule((size_t)TokenType::Variable, true),
        new MathLib::StringMatchLexerRule((size_t)TokenType::Abstraction, MathLib::MakeArray<MathLib::String>("->", "=>")),
        new MathLib::StringMatchLexerRule((size_t)TokenType::Application, MathLib::MakeArray<MathLib::String>('.', '^')),
        new MathLib::SingleCharLexerRule((size_t)TokenType::Comma, ','_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::TypeDeclaration, ':'_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::Assignment, '='_M)
    )), new MathLib::Parser(MathLib::MakeArray<MathLib::ParserLayer*>(
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Comma, (size_t)TokenType::Comma),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Assignment, (size_t)TokenType::Assignment),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::TypeDeclaration, (size_t)TokenType::TypeDeclaration),
        new MathLib::RightBinaryParserLayer((size_t)TokenType::Abstraction, (size_t)TokenType::Abstraction),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Application, (size_t)TokenType::Application),
        new MathLib::UnwrapperParserLayer((size_t)TokenType::ParenthesesStart, (size_t)TokenType::ParenthesesEnd),
        new MathLib::IdentityParserLayer((size_t)TokenType::Variable, (size_t)TokenType::Variable)
    )), optimizer);
    toolchain.LoadInput(fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read).ReadUntil('\0'));
    Context context;
    if (!context.TypeCheck(NodeToTerm(toolchain.GetNode()))) MathLib::Panic("Failed to type check the program");
    LogString(context.ToString());
    LogChar('\n');
    // TODO: Pattern matching
    /*
    add : Nat -> Nat -> Nat = (a : Nat) -> {
        0 -> a,
        (b : Nat, succ . b) -> succ . (add . a . b)
    }
    */
}