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

#ifndef MathLib_Cryptography_Compressor_GZIPHeader_H
#define MathLib_Cryptography_Compressor_GZIPHeader_H
#include <stdint.h>

namespace MathLib {
    struct GZIPHeader {
        enum class CompressionMethod : uint8_t {
            Deflate = 8,
        };
        enum class ExtraFlags : uint8_t {
            MaximumCompression = 2,
            FastestCompression = 4,
        };
        enum class OperatingSystem : uint8_t {
            FAT = 0x00,
            Amiga,
            VMS,
            Unix,
            VM,
            AtariTOS,
            HPFS,
            Macintosh,
            ZSystem,
            CPM,
            TOPS20,
            NTFS,
            QDOS,
            AcornRISCOS,
            Unknown = UINT8_MAX,
        };
        static constexpr uint16_t expectedSignature = 0x8b1f;
        uint16_t signature;
        CompressionMethod compressionMethod;
        bool text : 1;
        bool crc16 : 1;
        bool extraData : 1;
        bool name : 1;
        bool comment : 1;
        uint8_t reserved : 3;
        uint32_t time;
        ExtraFlags extraFlags;
        OperatingSystem os;

        GZIPHeader(void);
        GZIPHeader(bool text, bool crc16, bool extraData, bool name, bool comment, ExtraFlags extraFlags, OperatingSystem os);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif