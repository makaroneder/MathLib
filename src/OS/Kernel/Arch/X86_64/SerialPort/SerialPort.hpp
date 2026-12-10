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
#ifndef SerialPort_H
#define SerialPort_H
#include "SerialPortModemControlRegister.hpp"
#include "SerialPortLineControlRegister.hpp"
#include <Interfaces/Readable.hpp>
#include <Interfaces/Writable.hpp>

struct SerialPort : MathLib::Readable, MathLib::Writable {
    enum class Port : uint16_t {
        COM1 = 0x03f8,
        COM2 = 0x02f8,
        COM3 = 0x03e8,
        COM4 = 0x02e8,
        COM5 = 0x05f8,
        COM6 = 0x04f8,
        COM7 = 0x05e8,
        COM8 = 0x04e8,
    };
    enum class IOOffset : uint8_t {
        Buffer = 0,
        LowerDivisor = Buffer,
        InterruptEnableRegister,
        UpperDivisor = InterruptEnableRegister,
        InterruptIdentification,
        FirstInFirstOutControlRegisters = InterruptIdentification,
        LineControlRegister,
        ModemControlRegister,
        LineStatusRegister,
        ModemStatusRegister,
        ScratchRegister,
    };
    SerialPort(Port port);
    [[nodiscard]] bool Init(void);
    [[nodiscard]] virtual bool Skip(size_t size) override;
    [[nodiscard]] virtual size_t ReadSizedBuffer(void* buffer, size_t size) override;
    [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) override;

    private:
    Port port;

    [[nodiscard]] uint8_t Read(void);
    void Write(uint8_t value);
    [[nodiscard]] bool CanRead(void);
    [[nodiscard]] bool CanWrite(void);
    [[nodiscard]] SerialPortLineControlRegister GetLineControlRegister(void);
    void SetLineControlRegister(const SerialPortLineControlRegister& reg);
    void SetModemControlRegister(const SerialPortModemControlRegister& reg);
};

#endif
#endif