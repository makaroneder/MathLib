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
#include "../Arch.hpp"
#include "PIT.hpp"
#include "IO.hpp"
#include <Host.hpp>

PIT::PIT(void) {
    ArchSetInterrupts(false);
    WritePort<uint8_t>((uint16_t)Ports::CommandRegister, ((uint8_t)OperatingMode::RateGenerator << 1) | ((uint8_t)AccessMode::LowAndHighByte << 4) | ((uint8_t)Channel::Channel0 << 6));
    if (!SetReloadValue(UINT16_MAX + 1)) MathLib::Panic("Failed to set PIT reaload value");
    if (!RegisterIRQDevice(IRQ::PIT, this)) MathLib::Panic("Failed to register IRQ");
    ArchSetInterrupts(true);
}
PIT::~PIT(void) {
    if (!RegisterIRQDevice(IRQ::PIT, nullptr)) MathLib::Panic("Failed to unregister IRQ");
}
MathLib::num_t PIT::GetFrequency(void) const {
    return baseFrequency / GetReloadValue();
}
bool PIT::SetFrequency(MathLib::num_t frequency) {
    return SetReloadValue(baseFrequency / frequency);
}
size_t PIT::GetReloadValue(void) const {
    ArchSetInterrupts(false);
    const uint16_t ret = ReadPort<uint8_t>((uint16_t)Ports::Channel0) | (ReadPort<uint8_t>((uint16_t)Ports::Channel0) << 8);
    ArchSetInterrupts(true);
    return ret ? ret : UINT16_MAX + 1;
}
bool PIT::SetReloadValue(size_t value) {
    if (value > UINT16_MAX + 1 || !value) return false;
    if (value == UINT16_MAX + 1) value = 0;
    ArchSetInterrupts(false);
    WritePort<uint8_t>((uint16_t)Ports::Channel0, value);
    WritePort<uint8_t>((uint16_t)Ports::Channel0, value >> 8);
    ArchSetInterrupts(true);
    return true;
}

#endif