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

#ifndef MathLib_FileSystem_Path_H
#define MathLib_FileSystem_Path_H
#include "../Typedefs.hpp"
#include "../SingleTypePair.hpp"

namespace MathLib {
    [[nodiscard]] String RemoveLastPathElement(const Sequence<char>& path);
    [[nodiscard]] String AppendPath(const Sequence<char>& path1, const Sequence<char>& path2);
    [[nodiscard]] SingleTypePair<String> PopFirstPathElement(const Sequence<char>& path);
    [[nodiscard]] String RemoveBasePath(const Sequence<char>& basePath, const Sequence<char>& path);
    [[nodiscard]] SingleTypePair<String> RemoveBasePathAndPopFirstPathElement(const Sequence<char>& basePath, const Sequence<char>& path);
}

#endif