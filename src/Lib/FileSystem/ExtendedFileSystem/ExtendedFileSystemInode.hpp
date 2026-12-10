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

#ifndef MathLib_FileSystem_ExtendedFileSystem_Inode_H
#define MathLib_FileSystem_ExtendedFileSystem_Inode_H
#include <stdint.h>

namespace MathLib {
    struct ExtendedFileSystemInode {
        enum class Type : uint8_t {
            FIFO = 0x1,
            CharacterDevice,
            Directory = 0x4,
            BlockDevice = 0x6,
            File = 0x8,
            SymbolicLink = 0xa,
            UnixSocket = 0xc,
        };
        bool otherExecute : 1;
        bool otherWrite : 1;
        bool otherRead : 1;
        bool groupExecute : 1;
        bool groupWrite : 1;
        bool groupRead : 1;
        bool userExecute : 1;
        bool userWrite : 1;
        bool userRead : 1;
        bool sticky : 1;
        bool setGroupID : 1;
        bool setUserID : 1;
        uint8_t type : 4;
        uint16_t userID;
        uint32_t lowerSize;
        uint32_t lastAccessTime;
        uint32_t creationTime;
        uint32_t lastModificationTime;
        uint32_t deletionTime;
        uint16_t groupID;
        uint16_t hardLinkCount;
        uint32_t sectorCount;
        bool secureDeletion : 1;
        bool dontRemoveData : 1;
        bool compressed : 1;
        bool writeDataImmediately : 1;
        bool readOnly : 1;
        bool appendOnly : 1;
        bool ignoreInDump : 1;
        bool dontUpdateLastAccessTime : 1;
        uint32_t reserved : 21;
        bool hashIndexedDirectory : 1;
        bool afsDirectory : 1;
        bool journalFile : 1;
        uint32_t hurdTranslator;
        uint32_t directBlockPointer[12];
        uint32_t singlyIndirectBlockPointer;
        uint32_t doublyIndirectBlockPointer;
        uint32_t triplyIndirectBlockPointer;
        uint32_t generationNumber;
        uint32_t extendedAttributeBlock;
        uint32_t upperSize;
        uint32_t blockAddress;
        uint8_t fragmentNumber;
        uint8_t fragmentSize;
        uint16_t upperPermissions;
        uint16_t upperUserID;
        uint16_t upperGroupID;
        uint32_t authorUserID;

        [[nodiscard]] uint64_t GetSize(bool extendedFileSize) const;
    } __attribute__((packed));
}

#endif