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

#ifndef MathLib_FileSystem_ISO9660_VolumeDescriptor_H
#define MathLib_FileSystem_ISO9660_VolumeDescriptor_H
#include <stdint.h>

namespace MathLib {
    struct ISO9660VolumeDescriptor {
        static constexpr const char* expectedSignature = "CD001";
        static constexpr uint8_t expectedVersion = 0x01;
        enum class Type : uint8_t {
            BootRecord = 0,
            PrimaryVolumeDescriptor,
            SupplementaryVolumeDescriptor,
            VolumePartitionDescriptor,
            VolumeDescriptorSetTerminator = UINT8_MAX,
        } type;
        char signature[5];
        uint8_t version;

        ISO9660VolumeDescriptor(void);
        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif