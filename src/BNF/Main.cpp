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

#include "BNF.hpp"
#include <Cryptography/Compressor/BytePairEncoding/BytePairEncoding.hpp>
#include <iostream>

template <typename T>
T Evaluate(const MathLib::Tree<MathLib::String>& tree) {
    if (tree.name == "expr") {
        if (tree.data == "add") return Evaluate<T>(tree.children.At(1)) + Evaluate<T>(tree.children.At(2));
        if (tree.data == "sub") return Evaluate<T>(tree.children.At(1)) - Evaluate<T>(tree.children.At(2));
        if (tree.data == "mul") return Evaluate<T>(tree.children.At(1)) * Evaluate<T>(tree.children.At(2));
        if (tree.data == "div") return Evaluate<T>(tree.children.At(1)) / Evaluate<T>(tree.children.At(2));
        if (tree.data == "sqrt") return MathLib::Sqrt(Evaluate<T>(tree.children.At(1)));
        if (tree.data.IsEmpty()) {
            if (tree.children.At(1).name == "constant") {
                MathLib::String tmp;
                for (uint8_t i = 0; i < tree.children.At(1).children.GetSize(); i++)
                    tmp += tree.children.At(1).children.At(i).data;
                return MathLib::StringToNumber(tmp);
            }
        }
    }
    return MathLib::nan;
}
void Main(int, char**, MathLib::FileSystem&) {
    const BNF bnf = BNF(MathLib::MakeArray<BNFVariable>(
        BNFVariable("expr"_M, BNFValue(MathLib::MakeArray<BNFValue>(
            BNFValue("whitespace"_M, false),
            BNFValue(MathLib::MakeArray<BNFValue>(
                BNFValue("constant"_M, false),
                BNFValue(MathLib::MakeArray<BNFValue>(
                    BNFValue(MathLib::MakeArray<BNFValue>(
                        BNFValue("sqrt"_M, true)
                    ), false),
                    BNFValue("expr"_M, false)
                ), true),
                BNFValue(MathLib::MakeArray<BNFValue>(
                    BNFValue(MathLib::MakeArray<BNFValue>(
                        BNFValue("add"_M, true),
                        BNFValue("sub"_M, true),
                        BNFValue("mul"_M, true),
                        BNFValue("div"_M, true)
                    ), false),
                    BNFValue("expr"_M, false),
                    BNFValue("expr"_M, false)
                ), true)
            ), false)
        ), true)),
        BNFVariable("constant"_M, BNFValue(MathLib::MakeArray<BNFValue>(
            BNFValue("digit"_M, false),
            BNFValue(BNFValue::Type::Optional, BNFValue(MathLib::MakeArray<BNFValue>(
                BNFValue('.'_M, true),
                BNFValue("digit"_M, false)
            ), true))
        ), true)),
        BNFVariable("digit"_M, BNFValue(BNFValue::Type::KleenePlus, BNFValue(MathLib::Interval<char>('0', '9')))),
        BNFVariable("whitespace"_M, BNFValue(BNFValue::Type::KleeneStar, BNFValue(MathLib::MakeArray<BNFValue>(
            BNFValue(' '_M, true),
            BNFValue('\t'_M, true),
            BNFValue('\n'_M, true),
            BNFValue('\r'_M, true)
        ), false)))
    ));
    std::cout << bnf << std::endl;
    const MathLib::String expr = "add 1 sqrt 2.0";
    const MathLib::Tree<MathLib::String> ast = bnf.BuildAST(expr, "expr"_M);
    std::cout << ast << std::endl;
    std::cout << expr << std::endl;
    std::cout << Evaluate<MathLib::num_t>(ast) << std::endl;

    const MathLib::String data = "The original BPE algorithm operates by iteratively replacing the most common contiguous sequences of characters in a target text with unused 'placeholder' bytes. The iteration ends when no sequences can be found, leaving the target text effectively compressed. Decompression can be performed by reversing this process, querying known placeholder terms against their corresponding denoted sequence, using a lookup table. In the original paper, this lookup table is encoded and stored alongside the compressed text.";
    MathLib::num_t start = MathLib::GetTime();
    MathLib::BytePairEncoding bpe;
    std::cout << bpe.CheckEncryption<char>(data, MathLib::CipherKey()) << std::endl;
    std::cout << bpe.TestEncryption<char>(data, MathLib::CipherKey()) << std::endl;
    std::cout << MathLib::GetTime() - start << std::endl;
    // TODO: Train LLN on byte pair encoded data
}