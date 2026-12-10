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

#include "../../../Interfaces/Sequence/ExternArray.hpp"
#include "../../../String.hpp"
#include "../../../Memory.hpp"
#include "TARHeader.hpp"

namespace MathLib {
    bool TARHeader::IsValid(void) const {
        const size_t end = SizeOfArray(checksum) - 2;
        if (checksum[end] != '\0' || checksum[end + 1] != ' ') return false;
        char tmp[end];
        MemoryCopy(checksum, tmp, end);
        return GetChecksum() == StringToNumber(ExternArray<char>(tmp, end), 8);
    }
    size_t TARHeader::GetChecksum(void) const {
        const uint8_t* this8 = (const uint8_t*)this;
        uint8_t buff[512];
        for (uint16_t i = 0; i < 512; i++) buff[i] = this8[i];
        TARHeader* other = (TARHeader*)buff;
        for (uint8_t i = 0; i < SizeOfArray(checksum); i++) other->checksum[i] = ' ';
        size_t ret = 0;
        for (uint16_t i = 0; i < 512; i++) ret += buff[i];
        return ret;
    }
    String TARHeader::GetName(void) const {
        return path;
    }
    size_t TARHeader::GetSize(void) const {
        char tmp[SizeOfArray(size) - 1];
        MemoryCopy(size, tmp, SizeOfArray(tmp));
        return StringToNumber(ExternArray<char>(tmp, SizeOfArray(tmp)), 8);
    }
    size_t TARHeader::PaddSize(size_t size) {
        const size_t rem = size % 512;
        return rem ? size + 1024 - rem : size + 512;
    }
    bool TARHeader::Create(const Sequence<char>& path_, size_t dataSize) {
        type = Type::Normal;
        uint8_t end = path_.GetSize();
        for (uint8_t i = 0; i < SizeOfArray(path); i++) path[i] = i < end ? path_[i] : '\0';
        end = SizeOfArray(size) - 1;
        const String sizeStr = ToString(dataSize, 8, end);
        if (sizeStr.GetSize() != end) return false;
        for (uint8_t i = 0; i < end; i++) size[i] = sizeStr.At(i);
        size[end] = '\0';
        end = SizeOfArray(mode) - 1;
        for (uint8_t i = 0; i < end; i++)
            mode[i] = ownerID[i] = groupID[i] = '0';
        for (uint8_t i = 0; i < 3; i++) mode[end - i - 1] = '6';
        mode[end] = ownerID[end] = groupID[end] = '\0';
        for (uint8_t i = 0; i < SizeOfArray(lastModificationTime); i++) lastModificationTime[i] = '\0';
        for (uint8_t i = 0; i < SizeOfArray(linkedPath); i++) linkedPath[i] = '\0';
        end = SizeOfArray(checksum) - 2;
        const String checksumStr = ToString(GetChecksum(), 8, end);
        if (checksumStr.GetSize() != end) return false;
        for (uint8_t i = 0; i < end; i++) checksum[i] = checksumStr.At(i);
        checksum[end] = '\0';
        checksum[end + 1] = ' ';
        return true;
    }
}