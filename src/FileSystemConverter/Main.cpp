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

#include <FileSystem/Cipher/TAR/UnixStandardTAR/UnixStandardTAR.hpp>
#include <FileSystem/Cipher/TAR/GNUTAR/GNUTAR.hpp>
#include <FileSystem/Cipher/CipherFileSystem.hpp>
#include <FileSystem/Cipher/Ar/Ar.hpp>
#include <iostream>

MathLib::FileCipher* GetFileCipher(const MathLib::Sequence<char>& type) {
    if (type == "GNUTAR"_M) return new MathLib::GNUTAR();
    if (type == "TAR"_M) return new MathLib::TAR();
    if (type == "USTAR"_M) return new MathLib::UnixStandardTAR();
    if (type == "Ar"_M) return new MathLib::Ar();
    return nullptr;
}
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 3 || !(argc % 2)) MathLib::Panic("Usage: "_M + argv[0] + " <file system> <output file> (<input file> <input file name>)*");
    MathLib::File file = fs.Open(MathLib::String(argv[2]), MathLib::OpenMode::Write);
    MathLib::CipherFileSystem cipher = MathLib::CipherFileSystem(file, GetFileCipher(MathLib::String(argv[1])), MathLib::CipherKey());
    if (!cipher.Create()) MathLib::Panic("Failed to create file system");
    for (int i = 3; i < argc; i += 2) {
        std::cout << argv[i] << " => " << argv[i + 1] << std::endl;
        MathLib::File inputFile = fs.Open(MathLib::String(argv[i]), MathLib::OpenMode::Read);
        const size_t size = inputFile.GetSize();
        char buff[size];
        if (!inputFile.ReadBuffer(buff, size)) MathLib::Panic("Failed to read data from file");
        MathLib::File outputFile = cipher.Open(MathLib::String(argv[i + 1]), MathLib::OpenMode::Write);
        if (!outputFile.WriteBuffer(buff, size)) MathLib::Panic("Failed to write data to file");
    }
}