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
#include "AHCI.hpp"
#include "HBAMemory.hpp"
#include "../../../Disks.hpp"
#include "../PCI/PCIHeader0.hpp"
#include <Logger.hpp>
#include <String.hpp>

AHCIPort::AHCIPort(void) : port(nullptr), buffer(nullptr) {}
AHCIPort::AHCIPort(HBAPort* port) : port(port), buffer(new uint8_t[1024 + 256 * 33 + 1023]) {
    if (!buffer) MathLib::Panic("Failed to allocate AHCI buffer");
    port->Configure(buffer + (uintptr_t)buffer % 1024);
    if (!port->GetSize(sectors, bytesPerSector)) MathLib::Panic("Failed to get size of AHCI");
}
AHCIPort::~AHCIPort(void) {
    if (buffer) delete [] buffer;
}
size_t AHCIPort::GetSize(void) const {
    return sectors * bytesPerSector;
}
size_t AHCIPort::GetSectorSize(void) const {
    return bytesPerSector;
}
bool AHCIPort::ReadSectors(size_t sector, void* buff, size_t count) {
    return port->AccessPort(sector, count, buff, false);
}
bool AHCIPort::WriteSectors(size_t sector, const void* buff, size_t count) {
    return port->AccessPort(sector, count, (void*)buff, true);
}
bool InitAHCI(PCIHeader* header) {
    if (header->type) return false;
    HBAMemory* abar = (HBAMemory*)(uintptr_t)((PCIHeader0*)header)->bar[5];
    for (uint8_t i = 0; i < 32; i++) {
        if (abar->ports[i].IsValid()) {
            const HBAPort::Type tmp = abar->ports[i].GetType();
            MathLib::String type;
            switch (tmp) {
                case HBAPort::Type::ATAPI: {
                    type = "ATAPI";
                    break;
                }
                case HBAPort::Type::ATA: {
                    type = "ATA";
                    break;
                }
                case HBAPort::Type::SEMB: {
                    type = "SEMB";
                    break;
                }
                case HBAPort::Type::PM: {
                    type = "PM";
                    break;
                }
                default: type = "Unknown (0x"_M + MathLib::ToString((uint32_t)tmp, 16) + ')';
            }
            LogString("Found "_M + type + " on AHCI port " + MathLib::ToString(i) + '\n');
            AHCIPort* port = new AHCIPort(&abar->ports[i]);
            if (!port || !disks.Add(port)) return false;
        }
    }
    return true;
}

#endif