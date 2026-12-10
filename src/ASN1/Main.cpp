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

#include <FileSystem/FileSystem.hpp>
#include <DER/X509.hpp>
#include <Logger.hpp>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <ASN.1 binary file>");
    MathLib::DERTerm certificate;
    if (true) {
        MathLib::File file = fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read);
        if (!MathLib::ParseX509Certificate(certificate, file)) MathLib::Panic("Failed to parse DER");
    }
    LogString("Root: ");
    LogString(certificate.ToString());
    LogChar('\n');
}