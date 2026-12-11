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

#include "FileList.hpp"

MathLib::Array<MathLib::String> GetFileList(MathLib::FileSystem& fs) {
    const MathLib::Array<MathLib::FileInfo> fileInfos = fs.ReadDirectory(""_M);
    MathLib::Array<MathLib::String> fileList;
    for (const MathLib::FileInfo& fileInfo : fileInfos) {
        if (fileInfo.type != MathLib::FileInfo::Type::File) continue;
        if (!fileList.Add(fileInfo.path)) MathLib::Panic("Failed to read directory");
    }
    return fileList;
}