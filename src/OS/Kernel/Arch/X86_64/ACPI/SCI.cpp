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
#include "SCI.hpp"
#include "../IO.hpp"
#include <Logger.hpp>

SCI::SCI(void) : fadt(nullptr) {}
SCI::SCI(FADT* fadt) : fadt(fadt) {
    if (fadt->smiCommandPort && fadt->acpiEnable && fadt->acpiDisable) {
        WritePort<uint8_t>(fadt->smiCommandPort, fadt->acpiEnable);
        if (fadt->revision >= 0x02) {
            const FADT2* fadt2 = (const FADT2*)fadt;
            while (!(fadt2->pm1aControlBlock2.Read(GenericAddressStructure::AccessSize::U16Access).Get("Failed to read PM1A control block") & 1)) {}
        }
        else while (!(ReadPort<uint16_t>(fadt->pm1aControlBlock) & 1)) {}
    }
    if (!RegisterIRQDevice((IRQ)fadt->sciInterrupt, this)) MathLib::Panic("Failed to register IRQ");
}
SCI::~SCI(void) {
    if (fadt && !RegisterIRQDevice((IRQ)fadt->sciInterrupt, nullptr)) MathLib::Panic("Failed to unregister IRQ");
}
bool SCI::Reboot(void) {
    if (fadt->revision >= 0x02) {
        FADT2* fadt2 = (FADT2*)fadt;
        return fadt2->resetRegister.Write(fadt2->resetValue);
    }
    else return false;
}
void SCI::OnInterrupt(uintptr_t, Registers*, uintptr_t) {
    LogString("SCI\n");
    // TODO:
}

#endif