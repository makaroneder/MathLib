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

#include <Interfaces/Sequence/ByteDeviceSequence.hpp>
#include <Graph/Tree.hpp>
#include <String.hpp>
#include <iostream>

MathLib::Tree<size_t> GenerateHeaderTreeInternal(MathLib::FileSystem& fileSystem, const MathLib::Sequence<char>& basePath, const MathLib::Sequence<char>& path, MathLib::Array<MathLib::Tree<size_t>>& visited) {
    MathLib::Tree<size_t> ret = MathLib::Tree<size_t>(path, 0);
    for (const MathLib::Tree<size_t>& x : visited)
        if (x.name == path) return x;
    MathLib::File file = fileSystem.Open(path, MathLib::OpenMode::Read);
    const MathLib::ByteDeviceSequence<char> sequence = MathLib::ByteDeviceSequence<char>(file);
    const size_t size = file.GetSize();
    size_t i = 0;
    while (i < size) {
        i = sequence.Find("#include"_M, i);
        if (i == SIZE_MAX) continue;
        i += 8;
        MathLib::SkipWhiteSpace(sequence, i);
        char end;
        switch (sequence.At(i++)) {
            case '"': {
                end = '"';
                break;
            }
            case '<': {
                end = '>';
                break;
            }
            default: return MathLib::Tree<size_t>();
        }
        const size_t endIndex = sequence.Find(end, i);
        if (endIndex == SIZE_MAX) return MathLib::Tree<size_t>();
        const MathLib::Array<MathLib::String> pathSplit = MathLib::Split(MathLib::SubString(sequence, i, endIndex - i), '/'_M, false);
        MathLib::Array<MathLib::String> basePathSplit = MathLib::Split(basePath, '/'_M, false);
        i = endIndex + 1;
        for (const MathLib::Sequence<char>& str : pathSplit) {
            if (str == "."_M) continue;
            else if (str == ".."_M) {
                MathLib::Array<MathLib::String> tmp = MathLib::Array<MathLib::String>(basePathSplit.GetSize() - 1);
                for (size_t i = 0; i < tmp.GetSize(); i++) tmp.At(i) = basePathSplit.At(i);
                basePathSplit = tmp;
            }
            else if (!basePathSplit.Add(MathLib::CollectionToString(str))) return MathLib::Tree<size_t>();
        }
        const size_t size = basePathSplit.GetSize();
        MathLib::String bp = "";
        for (size_t i = 1; i < size; i++) bp += basePathSplit.At(i - 1) + '/';
        const MathLib::String p = basePathSplit.At(size - 1);
        if (!ret.Add(end == '>' ? MathLib::Tree<size_t>(p, 0) : GenerateHeaderTreeInternal(fileSystem, MathLib::SubString(bp, 0, bp.GetSize() - 1), bp + p, visited))) return MathLib::Tree<size_t>();
    }
    const size_t tmp = ret.children.GetSize();
    ret.data = tmp;
    for (size_t i = 0; i < tmp; i++)
        ret.data += ret.children.At(i).data;
    return visited.Add(ret) ? ret : MathLib::Tree<size_t>();
}
MathLib::Tree<size_t> GenerateHeaderTree(MathLib::FileSystem& fileSystem, const MathLib::Sequence<char>& basePath, const MathLib::Sequence<char>& path) {
    MathLib::Array<MathLib::Tree<size_t>> visited;
    return GenerateHeaderTreeInternal(fileSystem, basePath, path, visited);
}
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <file>");
    MathLib::Array<MathLib::String> split = MathLib::Split(MathLib::String(argv[1]), '/'_M, false);
    MathLib::String basePath = "";
    for (size_t i = 0; i < split.GetSize() - 1; i++) basePath += split.At(i) + '/';
    const MathLib::num_t tmp = MathLib::GetTime();
    std::cout << GenerateHeaderTree(fs, MathLib::SubString(basePath, 0, basePath.GetSize() - 1), MathLib::String(argv[1])) << std::endl;
    std::cout << "Time: " << MathLib::GetTime() - tmp << std::endl;
}