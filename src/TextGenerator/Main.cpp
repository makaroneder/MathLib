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

#include <Interfaces/Sequence/TransformSequence.hpp>
#include <Interfaces/Sequence/SubSequence.hpp>
#include <FileSystem/FileSystem.hpp>
#include <Interfaces/FunctionT.hpp>
#include <Logger.hpp>
#include <Host.hpp>

MathLib::Array<MathLib::String> SplitIntoWords(const MathLib::String& str) {
    const size_t size = str.GetSize();
    MathLib::Array<MathLib::String> ret;
    MathLib::String current;
    for (size_t i = 0; i < size; i++) {
        const char chr = str.AtUnsafe(i);
        if (!MathLib::IsWhiteSpace(chr)) current += chr;
        else if (!ret.Add(current) || !current.Reset()) return MathLib::Array<MathLib::String>();
        if (i + 1 == size && !ret.Add(current)) return MathLib::Array<MathLib::String>();
    }
    return ret;
}
MathLib::Array<size_t> GetNextWords(const MathLib::Sequence<MathLib::String>& text, const MathLib::Sequence<size_t>& index) {
    const size_t size = text.GetSize();
    const size_t wordCount = index.GetSize();
    const MathLib::TransformSequence<MathLib::String, size_t> words = MathLib::TransformSequence<MathLib::String, size_t>(index, text);
    MathLib::Array<size_t> ret;
    size_t start = 0;
    while (true) {
        start = text.Find(words, start);
        if (start == SIZE_MAX) break;
        start += wordCount;
        if (start >= size) break;
        if (!ret.Add(start)) return MathLib::Array<size_t>();
    }
    return ret;
}
size_t Random(size_t min, size_t max) {
    return MathLib::Round(MathLib::RandomNumber<MathLib::num_t>(min, max));
}
void Main(int, char**, MathLib::FileSystem&) {
    #ifndef Debug
    srand(time(nullptr));
    #endif
    const MathLib::String data = "0 0 0 1 0 1 1 1 1 0 0 0 0 1 0"_M;
    const MathLib::Array<MathLib::String> text = SplitIntoWords(data);
    const size_t maxSize = 10;
    const size_t order = 2;
    MathLib::Array<size_t> words = MathLib::MakeArray<size_t>(Random(0, text.GetSize() - 1));
    for (size_t i = 0; i < maxSize; i++) {
        const size_t wordCount = words.GetSize();
        if (i) LogChar(' ');
        LogString(text.AtUnsafe(words.AtUnsafe(wordCount - 1)));
        const MathLib::Array<size_t> next = GetNextWords(text, MathLib::SubSequence<size_t>(words, MathLib::Interval<size_t>(wordCount - MathLib::Min<size_t>(wordCount, order), wordCount)));
        const size_t size = next.GetSize();
        if (!size) break;
        if (!words.Add(next.AtUnsafe(Random(0, size - 1)))) MathLib::Panic("Failed to add word to history");
    }
    LogChar('\n');
}