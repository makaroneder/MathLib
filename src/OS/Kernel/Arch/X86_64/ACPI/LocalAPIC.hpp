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
#ifndef LocalAPIC_H
#define LocalAPIC_H
#include <stdint.h>

// TODO: Custom struct for spurious interrupt vector, icr[0]
struct LVT {
    enum class Type : uint8_t {
        NMI = 0b100,
    };
    uint8_t vector;
    Type type : 3;
    uint8_t reserved1 : 1;
    bool pending : 1;
    bool lowTriggeredPolarity : 1;
    bool remoteIRR : 1;
    bool levelTriggered : 1;
    bool mask : 1;
    uint64_t reserved2;
    uint64_t reserved3 : 40;
} __attribute__((packed));
struct LocalAPICRegister {
    uint32_t value;
    uint64_t reserved1;
    uint32_t reserved2;
} __attribute__((packed));
struct LocalAPIC {
    LocalAPICRegister reserved1[2];
    LocalAPICRegister id;
    LocalAPICRegister version;
    LocalAPICRegister reserved2[4];
    LocalAPICRegister tpr;
    LocalAPICRegister apr;
    LocalAPICRegister ppr;
    LocalAPICRegister eoi;
    LocalAPICRegister rrd;
    LocalAPICRegister logicalDestination;
    LocalAPICRegister destinationFormat;
    LocalAPICRegister spuriousInterruptVector;
    LocalAPICRegister isr[8];
    LocalAPICRegister tmr[8];
    LocalAPICRegister irr[8];
    LocalAPICRegister errorStatus;
    LocalAPICRegister reserved3[6];
    LVT lvtCMCI;
    LocalAPICRegister icr[2];
    LVT lvtTimer;
    LVT lvtThermalSensor;
    LVT lvtPerformanceMonitoringCounters;
    LVT lvtLint[2];
    LVT lvtError;
    LocalAPICRegister initialTimerCount;
    LocalAPICRegister currentTimerCount;
    LocalAPICRegister reserved4[4];
    LocalAPICRegister timerDivideConfiguration;
    LocalAPICRegister reserved5;
} __attribute__((packed));

#endif
#endif