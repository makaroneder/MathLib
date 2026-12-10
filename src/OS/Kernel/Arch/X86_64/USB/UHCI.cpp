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
#include "UHCI.hpp"
#include "../PCI/PCIHeader0.hpp"
#include <Host.hpp>

UHCI::UHCI(PCIHeader* header) {
    if (header->type) MathLib::Panic("Invalid header type");
    base = ((UHCIConfigurationSpace*)(uintptr_t)((PCIHeader0*)header)->bar[4])->ioBase;
    for (uint8_t i = 0; i <= 2; i += 2) {
        UHCIStatusRegister port = Read<uint16_t>(0x10 + i);
        port.reset = true;
        Write<uint16_t>(0x10 + i, port.value);
        for (size_t i = 0; i < 1000; i++) {}
        port.reset = false;
        Write<uint16_t>(0x10 + i, port.value);
    }
    // TODO:
}

#endif