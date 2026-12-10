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

#include "ExtendedFileSystemSuperblock.hpp"

namespace MathLib {
    bool ExtendedFileSystemSuperblock::IsValid(void) const {
        return signature == expectedSignature;
    }
    uint32_t ExtendedFileSystemSuperblock::GetFirstFreeInode(void) const {
        return majorVersion < 1 ? 11 : firstFreeInode;
    }
    uint16_t ExtendedFileSystemSuperblock::GetInodeSize(void) const {
        return majorVersion < 1 ? 128 : inodeSize;
    }
    uint64_t ExtendedFileSystemSuperblock::GetBlockSize(void) const {
        return (uint64_t)1024 << blockSizeLog;
    }
    uint64_t ExtendedFileSystemSuperblock::GetFragmentSize(void) const {
        return (uint64_t)1024 << fragmentSizeLog;
    }
}