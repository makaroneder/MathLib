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
#include "PS2Device.hpp"
#include "../IO.hpp"
#include "PS2.hpp"

PS2Device::PS2Device(bool second) : second(second) {}
bool PS2Device::RegisterDevice(bool init) {
    return RegisterIRQDevice(second ? IRQ::SecondPS2 : IRQ::FirstPS2, init ? this : nullptr);
}
MathLib::Expected<uint8_t> PS2Device::Read(void) const {
    return Await8042(false) ? MathLib::Expected<uint8_t>(ReadPort<uint8_t>(0x60)) : MathLib::Expected<uint8_t>();
}
bool PS2Device::Write(uint8_t value) {
    if (!Await8042(true)) return false;
    else if (second) {
        WritePort<uint8_t>(0x64, 0xd4);
        if (!Await8042(true)) return false;
    }
    WritePort<uint8_t>(0x60, value);
    return true;
}
MathLib::Expected<uint8_t> PS2Device::SendCommand(uint8_t command) {
    return Write(command) ? Read() : MathLib::Expected<uint8_t>();
}
MathLib::Expected<uint16_t> PS2Device::GetID(void) {
    MathLib::Expected<uint8_t> tmp = SendCommand(0xf5);
    if (!tmp.HasValue() || tmp.Get() != (uint8_t)Response::Acknowledge) return MathLib::Expected<uint16_t>();
    tmp = SendCommand(0xf2);
    if (!tmp.HasValue() || tmp.Get() != (uint8_t)Response::Acknowledge) return MathLib::Expected<uint16_t>();
    tmp = Read();
    if (!tmp.HasValue()) return MathLib::Expected<uint16_t>();
    uint16_t type = tmp.Get();
    if (type == 0xab || type == 0xac) {
        tmp = Read();
        if (!tmp.HasValue()) return MathLib::Expected<uint16_t>();
        type = tmp.Get() | type << 8;
    }
    tmp = SendCommand(0xf4);
    return tmp.HasValue() && tmp.Get() == (uint8_t)Response::Acknowledge ? MathLib::Expected<uint16_t>(type) : MathLib::Expected<uint16_t>();
}
void PS2Device::OnInterrupt(uintptr_t, Registers*, uintptr_t) {}

#endif