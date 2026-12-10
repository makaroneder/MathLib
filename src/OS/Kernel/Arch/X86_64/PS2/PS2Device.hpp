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
#ifndef PS2Device_H
#define PS2Device_H
#include "../Interrupts/InterruptDevice.hpp"
#include <Expected.hpp>

struct PS2Device : InterruptDevice {
    enum class Response : uint8_t {
        Acknowledge = 0xfa,
        Resend = 0xfe,
    };
    PS2Device(bool second);
    [[nodiscard]] MathLib::Expected<uint8_t> Read(void) const;
    [[nodiscard]] bool Write(uint8_t value);
    [[nodiscard]] MathLib::Expected<uint8_t> SendCommand(uint8_t command);
    [[nodiscard]] MathLib::Expected<uint16_t> GetID(void);
    virtual void OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) override;

    protected:
    [[nodiscard]] bool RegisterDevice(bool init);

    private:
    bool second;
};

#endif
#endif