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

#include "TestCase.hpp"
#include <FileSystem/Directory.hpp>
#include <Tests/Test.hpp>
#include <iostream>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    // TODO: CFB1 CFB8 CFB128
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <test directory>");
    MathLib::Directory directory = MathLib::Directory(fs, MathLib::String(argv[1]));
    const MathLib::Array<MathLib::FileInfo> testCases = directory.ReadDirectory(""_M);
    MathLib::Test test;
    size_t unsupportedTests = 0;
    for (const MathLib::FileInfo& testCase : testCases) {
        MathLib::File file = directory.Open(testCase.path, MathLib::OpenMode::Read);
        const MathLib::String str = file.ReadUntil('\0');
        const TestCase tmp = TestCase(str);
        if (!tmp.IsValid()) {
            unsupportedTests++;
            std::cout << "Unsupported test: " << testCase.path << std::endl;
            continue;
        }
        const size_t size = tmp.GetTests();
        for (size_t i = 0; i < size; i++)
            if (!test.ReportRecord(MathLib::Record(testCase.path + ':' + MathLib::ToString(i, 10), tmp.IsOkay(i)))) MathLib::Panic("Failed to report test record");
    }
    std::cout << test << std::endl;
    std::cout << "Unsupported tests: " << unsupportedTests << std::endl;
}