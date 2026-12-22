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

#include <FileSystem/ExtendedFileSystem/ExtendedFileSystem.hpp>
#include <FileSystem/ISO9660/ISO9660.hpp>
#include <FileSystem/FAT/FAT.hpp>
#include <Logger.hpp>
#include <Defer.hpp>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 3) MathLib::Panic("Usage: "_M + argv[0] + " <file system> <input file>");
    MathLib::File file = fs.Open(MathLib::String(argv[2]), MathLib::OpenMode::Read);
    MathLib::FileSystem* targetFS = nullptr;
    defer({ delete targetFS; });
    if ("FAT"_M == argv[1]) targetFS = new MathLib::FAT(file);
    else if ("ISO9660"_M == argv[1]) targetFS = new MathLib::ISO9660(file);
    else if ("EXT"_M == argv[1]) targetFS = new MathLib::ExtendedFileSystem(file);
    else MathLib::Panic("Unknown file system: "_M + argv[1]);
    if (!targetFS) MathLib::Panic("Failed to allocate file system");
    if (!targetFS->ListFiles(MathLib::logger, ""_M, SIZE_MAX)) MathLib::Panic("Failed to list files");
}