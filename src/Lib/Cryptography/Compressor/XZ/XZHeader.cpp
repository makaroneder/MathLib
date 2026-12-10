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

#include "XZHeader.hpp"
#include "XZCRC32Key.hpp"

namespace MathLib {
    XZHeader::XZHeader(void) : flags(), crc32(0) {}
    XZHeader::XZHeader(const XZFlags& flags) : flags(flags) {
        for (uint8_t i = 0; i < SizeOfArray(expectedSignature); i++) signature[i] = expectedSignature[i];
        const Array<uint8_t> tmp = CRC().Encrypt(flags.GetFlags(), xzCRC32Key);
        crc32 = tmp.GetSize() == sizeof(uint32_t) ? *(const uint32_t*)tmp.GetValue() : 0;
    }
    bool XZHeader::IsValid(void) const {
        for (uint8_t i = 0; i < SizeOfArray(expectedSignature); i++)
            if (signature[i] != expectedSignature[i]) return false;
        const Array<uint8_t> tmp = CRC().Encrypt(flags.GetFlags(), xzCRC32Key);
        return tmp.GetSize() == sizeof(uint32_t) && *(const uint32_t*)tmp.GetValue() == crc32;
    }
}