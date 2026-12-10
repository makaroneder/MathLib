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

#ifndef MathLib_FileSystem_Cipher_File_H
#define MathLib_FileSystem_Cipher_File_H
#include "../../Typedefs.hpp"
#include "../OpenMode.hpp"

namespace MathLib {
    struct CipherFile {
        String path;
        size_t position;
        size_t size;
        OpenMode mode;
        bool free;
        
        CipherFile(size_t position = SIZE_MAX, size_t size = SIZE_MAX, const Sequence<char>& path = ""_M, OpenMode mode = OpenMode::Read);
        [[nodiscard]] bool operator==(const CipherFile& other) const;
        [[nodiscard]] bool operator!=(const CipherFile& other) const;
    };
}

#endif