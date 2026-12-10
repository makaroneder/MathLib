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

#include <Chemistry/ChemicalReaction.hpp>
#include <String.hpp>
#include <iostream>

[[nodiscard]] MathLib::ChemicalMolecule ParseMolecule(const MathLib::Sequence<char>& str, size_t& i) {
    const size_t size = str.GetSize();
    MathLib::Array<MathLib::ChemicalElement> elements;
    MathLib::SkipWhiteSpace(str, i);
    while (i < size && MathLib::IsUpper(str.At(i))) {
        MathLib::String name = str.At(i++);
        while (i < size && MathLib::IsLower(str.At(i))) name += str.At(i++);
        MathLib::String count;
        while (i < size && MathLib::IsDigit(str.At(i))) count += str.At(i++);
        if (!elements.Add(MathLib::ChemicalElement(name, count.IsEmpty() ? 1 : MathLib::StringToNumber(count), false))) return MathLib::ChemicalMolecule();
    }
    return MathLib::ChemicalMolecule(elements, 1);
}
[[nodiscard]] MathLib::Array<MathLib::ChemicalReaction> ParseReactions(const MathLib::Sequence<char>& str) {
    MathLib::Array<MathLib::ChemicalReaction> ret;
    const MathLib::Array<MathLib::String> split = MathLib::Split(str, '\n'_M, false);
    for (const MathLib::Sequence<char>& str : split) {
        const size_t size = str.GetSize();
        MathLib::Array<MathLib::ChemicalMolecule> left;
        size_t i = 0;
        while (i < size) {
            if (!left.Add(ParseMolecule(str, i))) return MathLib::Array<MathLib::ChemicalReaction>();
            MathLib::SkipWhiteSpace(str, i);
            if (i < size && str.At(i) == '+') {
                i++;
                MathLib::SkipWhiteSpace(str, i);
            }
            else if (i + 1 < size && str.At(i) == '=' && str.At(i + 1) == '>') {
                i += 2;
                MathLib::SkipWhiteSpace(str, i);
                break;
            }
        }
        MathLib::Array<MathLib::ChemicalMolecule> right;
        while (i < size) {
            if (!right.Add(ParseMolecule(str, i))) return MathLib::Array<MathLib::ChemicalReaction>();
            MathLib::SkipWhiteSpace(str, i);
            if (i < size && str.At(i) == '+') {
                i++;
                MathLib::SkipWhiteSpace(str, i);
            }
        }
        if (!ret.Add(MathLib::ChemicalReaction(left, right))) return MathLib::Array<MathLib::ChemicalReaction>();
    }
    return ret;
}
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <input file>");
    const MathLib::num_t start = MathLib::GetTime();
    const MathLib::Array<MathLib::ChemicalReaction> reactions = ParseReactions(fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read).ReadUntil('\0'));
    for (size_t i = 0; i < reactions.GetSize(); i++)
        std::cout << reactions.At(i) << '\n' << reactions.At(i).Balance().Get("Failed to balance chemical reaction") << (i + 1 == reactions.GetSize() ? "" : "\n") << std::endl;
    std::cout << "Time: " << MathLib::GetTime() - start << std::endl;
}