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
#ifndef SerialPortFirstInFirstOutControlRegister_H
#define SerialPortFirstInFirstOutControlRegister_H
#include <stdint.h>

struct SerialPortFirstInFirstOutControlRegister {
    enum class InterruptTriggerLevel : uint8_t {
        One = 0b00,
        Four = 0b01,
        Eight = 0b10,
        Fourteen = 0b11,
    };
    SerialPortFirstInFirstOutControlRegister(void);

    bool enable : 1;
    bool clearReceive : 1;
    bool clearTransmit : 1;
    bool dmaModeSelect : 1;
    uint8_t reserved : 2;
    uint8_t interruptTriggerLevel : 2;
} __attribute__((packed));

#endif
#endif