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

#ifndef MathLib_FileSystem_VFS_Entry_H
#define MathLib_FileSystem_VFS_Entry_H
#include "../FileSystem.hpp"

namespace MathLib {
    struct VFSEntry;
    struct VFSEntry : Comparable<VFSEntry> {
        FileSystem* fs;
        String mountpoint;
        bool removed;

        VFSEntry(void);
        VFSEntry(FileSystem* fs, const Sequence<char>& mountpoint);
        [[nodiscard]] virtual bool Equals(const VFSEntry& other) const override;
    };
}

#endif