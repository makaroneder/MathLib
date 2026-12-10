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
#ifndef SerialPortLineControlRegister_H
#define SerialPortLineControlRegister_H
#include <stdint.h>

struct SerialPortLineControlRegister {
    enum class StopBits : uint8_t {
        One,
        OneAndHalf,
        Two,
    };
    enum class Parity : uint8_t {
        None = 0b000,
        Odd = 0b001,
        Even = 0b011,
        Mark = 0b101,
        Space = 0b111,
    };
    SerialPortLineControlRegister(void);
    [[nodiscard]] uint8_t GetDataBits(void) const;
    [[nodiscard]] StopBits GetStopBits(void) const;

    uint8_t dataBits : 2;
    bool stopBits : 1;
    uint8_t parity : 3;
    bool breakEnable : 1;
    bool divisorLatchAccess : 1;
} __attribute__((packed));

#endif
#endif