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
#ifndef FADT_H
#define FADT_H
#include "FACS.hpp"
#include "../CMOS.hpp"
#include "GenericAddressStructure.hpp"
#include <ACPI/DSDT.hpp>

struct FADT : MathLib::ACPITable {
    static constexpr const char* expectedSignature = "FACP";
    enum class PreferredPowerManagementProfile : uint8_t {
        Unspecified = 0,
        Desktop,
        Mobile,
        Workstation,
        EnterpriseServer,
        SOHOServer,
        AplliancePC,
        PerformanceServer,
    };

    uint32_t facs;
    uint32_t dsdt;
    uint8_t reserved;
    PreferredPowerManagementProfile preferredPowerManagementProfile;
    uint16_t sciInterrupt;
    uint32_t smiCommandPort;
    uint8_t acpiEnable;
    uint8_t acpiDisable;
    uint8_t s4BIOSReq;
    uint8_t pStateControl;
    uint32_t pm1aEventBlock;
    uint32_t pm1bEventBlock;
    uint32_t pm1aControlBlock;
    uint32_t pm1bControlBlock;
    uint32_t pm2ControlBlock;
    uint32_t pmTimerBlock;
    uint32_t gpe0Block;
    uint32_t gpe1Block;
    uint8_t pm1EventLength;
    uint8_t pm1ControlLength;
    uint8_t pm2ControlLength;
    uint8_t pmTimerLength;
    uint8_t gpe0Length;
    uint8_t gpe1Length;
    uint8_t gpe1Base;
    uint8_t cStateControl;
    uint16_t worstC2Latency;
    uint16_t worstC3Latency;
    uint16_t flushSize;
    uint16_t flushStride;
    uint8_t dutyOffset;
    uint8_t dutyWidth;
    uint8_t dayAlarm;
    uint8_t monthAlarm;
    CMOS::Register rtcCenturyRegister;
    uint16_t bootArchitectureFlags;

    FACS* GetFACS(void);
    MathLib::DSDT* GetDSDT(void);
} __attribute__((packed));
struct FADT2 : FADT {
    uint8_t reserved1;
    uint32_t flags;
    GenericAddressStructure resetRegister;
    uint8_t resetValue;
    uint8_t reserved2[3];
    uint64_t facs2;
    uint64_t dsdt2;
    GenericAddressStructure pm1aEventBlock2;
    GenericAddressStructure pm1bEventBlock2;
    GenericAddressStructure pm1aControlBlock2;
    GenericAddressStructure pm1bControlBlock2;
    GenericAddressStructure pm2ControlBlock2;
    GenericAddressStructure pmTimerBlock2;
    GenericAddressStructure gpe0Block2;
    GenericAddressStructure gpe1Block2;

    FACS* GetFACS(void);
    MathLib::DSDT* GetDSDT(void);
} __attribute__((packed));

#endif
#endif