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

#ifdef __x86_64__
#ifndef GenericAddressStructure_H
#define GenericAddressStructure_H
#include <Expected.hpp>

struct GenericAddressStructure {
    enum class AddressSpace : uint8_t {
        SystemMemory = 0,
        SystemIO,
        PCIConfigurationSpace,
        EmbeddedController,
        SystemManagementBus,
        SystemCMOS,
        PCIDeviceBARTarget,
        IntelligentPlatformManagementInfrastructure,
        GeneralPurposeIO,
        GenericSerialBus,
        PlatformCommunicationChannel,
    };
    enum class AccessSize : uint8_t {
        Undefined = 0,
        U8Access,
        U16Access,
        U32Access,
        U64Access,
    };
    [[nodiscard]] MathLib::Expected<uint64_t> Read(AccessSize legacySize = AccessSize::Undefined) const;
    [[nodiscard]] bool Write(uint64_t value, AccessSize legacySize = AccessSize::Undefined);

    AddressSpace addressSpace;
    uint8_t bitWidth;
    uint8_t bitOffset;
    AccessSize accessSize;
    uint64_t address;
} __attribute__((packed));

#endif
#endif