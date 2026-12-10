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
#ifndef SerialPortInterruptIdentificationRegister_H
#define SerialPortInterruptIdentificationRegister_H
#include <stdint.h>

struct SerialPortInterruptIdentificationRegister {
    enum class InterruptState : uint8_t {
        ModemStatus = 0b00,
        TransmitterEmpty = 0b01,
        ReceiverDataAvailable = 0b10,
        ReceiverLineStatus = 0b11,
    };
    enum class FirstInFirstOutBufferState : uint8_t {
        None = 0b00,
        Unusable = 0b01,
        Enabled = 0b10,
    };

    bool interruptNotPending : 1;
    uint8_t interruptState : 2;
    bool timeoutInterruptPending : 1;
    uint8_t reserved : 2;
    uint8_t firstInFirstOutBufferState : 2;
} __attribute__((packed));

#endif
#endif