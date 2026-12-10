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

#include "Sequent.hpp"
#include <Compiler/Parser/LeftBinaryParserLayer.hpp>
#include <Compiler/Parser/UnwrapperParserLayer.hpp>
#include <Compiler/Lexer/StringMatchLexerRule.hpp>
#include <Compiler/Parser/IdentityParserLayer.hpp>
#include <Compiler/Lexer/IdentifierLexerRule.hpp>
#include <Compiler/Lexer/SingleCharLexerRule.hpp>
#include <Compiler/Lexer/WhitespaceLexerRule.hpp>
#include <Compiler/Parser/UnaryParserLayer.hpp>
#include <Interfaces/IdentityFunction.hpp>
#include <Compiler/Toolchain.hpp>
#include <iostream>

enum class TokenType : uint8_t {
    Comma,
    Turnstile,
    ParenthesesStart,
    ParenthesesEnd,
    Variable,
    Conjunction,
    Disjunction,
    Implication,
    Negation,
};
[[nodiscard]] Formula FromNodeInternal(const MathLib::ParserNode& node) {
    switch ((TokenType)node.GetType()) {
        case TokenType::Variable: return Formula(node.GetData());
        case TokenType::Conjunction: return Formula(Formula::Type::Conjunction, MathLib::MakeArray<Formula>(FromNodeInternal(node.At(0)), FromNodeInternal(node.At(1))));
        case TokenType::Disjunction: return Formula(Formula::Type::Disjunction, MathLib::MakeArray<Formula>(FromNodeInternal(node.At(0)), FromNodeInternal(node.At(1))));
        case TokenType::Implication: return Formula(Formula::Type::Implication, MathLib::MakeArray<Formula>(FromNodeInternal(node.At(0)), FromNodeInternal(node.At(1))));
        case TokenType::Negation: return Formula(Formula::Type::Negation, MathLib::MakeArray<Formula>(FromNodeInternal(node.At(0))));
        default: return Formula();
    }
}
[[nodiscard]] MathLib::Array<Formula> FromCommaNode(const MathLib::ParserNode& node) {
    if (node.GetType() != (size_t)TokenType::Comma) return MathLib::MakeArray<Formula>(FromNodeInternal(node));
    MathLib::Array<Formula> tmp = FromCommaNode(node.At(0));
    tmp += FromCommaNode(node.At(1));
    return tmp;
}
[[nodiscard]] Sequent FromNode(const MathLib::ParserNode& node) {
    return node.GetType() == (size_t)TokenType::Turnstile ? Sequent(FromCommaNode(node.At(0)), FromCommaNode(node.At(1))) : Sequent(MathLib::Array<Formula>(), FromCommaNode(node));
}
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <input file>");
    const MathLib::IdentityFunction<MathLib::ParserNode, MathLib::ParserNode> optimizer;
    MathLib::Toolchain toolchain = MathLib::Toolchain(new MathLib::Lexer(MathLib::MakeArray<MathLib::LexerRule*>(
        new MathLib::WhitespaceLexerRule(SIZE_MAX),
        new MathLib::IdentifierLexerRule((size_t)TokenType::Variable, true),
        new MathLib::SingleCharLexerRule((size_t)TokenType::Comma, ','_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::ParenthesesStart, '('_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::ParenthesesEnd, ')'_M),
        new MathLib::StringMatchLexerRule((size_t)TokenType::Turnstile, "|-"_M),
        new MathLib::StringMatchLexerRule((size_t)TokenType::Conjunction, "&&"_M),
        new MathLib::StringMatchLexerRule((size_t)TokenType::Disjunction, "||"_M),
        new MathLib::StringMatchLexerRule((size_t)TokenType::Implication, "->"_M),
        new MathLib::SingleCharLexerRule((size_t)TokenType::Negation, '!'_M)
    )), new MathLib::Parser(MathLib::MakeArray<MathLib::ParserLayer*>(
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Turnstile, (size_t)TokenType::Turnstile),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Comma, (size_t)TokenType::Comma),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Conjunction, (size_t)TokenType::Conjunction),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Disjunction, (size_t)TokenType::Disjunction),
        new MathLib::LeftBinaryParserLayer((size_t)TokenType::Implication, (size_t)TokenType::Implication),
        new MathLib::UnaryParserLayer((size_t)TokenType::Negation, (size_t)TokenType::Negation),
        new MathLib::UnwrapperParserLayer((size_t)TokenType::ParenthesesStart, (size_t)TokenType::ParenthesesEnd),
        new MathLib::IdentityParserLayer((size_t)TokenType::Variable, (size_t)TokenType::Variable)
    )), optimizer);
    toolchain.LoadInput(fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read).ReadUntil('\0'));
    const Sequent sequent = FromNode(toolchain.GetNode());
    std::cout << sequent << std::endl;
    std::cout << sequent.Prove() << std::endl;
}