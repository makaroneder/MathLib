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

#ifndef MathLib_FileSystem_FileInfo_H
#define MathLib_FileSystem_FileInfo_H
#include "../Interfaces/Printable.hpp"

namespace MathLib {
    struct FileInfo;
    struct FileInfo : Comparable<FileInfo>, Printable {
        enum class Type : uint8_t {
            Unknown,
            File,
            Directory,
        };
        static constexpr const char* typeStr[] = {
            "Unknown",
            "File",
            "Directory",
        };
        String path;
        Type type;

        FileInfo(Type type = Type::Unknown, const Sequence<char>& path = ""_M);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] virtual bool Equals(const FileInfo& other) const override;
    };
}

#endif