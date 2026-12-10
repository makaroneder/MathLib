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
#ifndef AHCI_H
#define AHCI_H
#include "HBAPort.hpp"
#include "../PCI/PCIHeader.hpp"
#include <Interfaces/SectorByteDevice.hpp>

struct AHCIPort : MathLib::SectorByteDevice {
    AHCIPort(void);
    AHCIPort(HBAPort* port);
    virtual ~AHCIPort(void) override;
    [[nodiscard]] virtual size_t GetSize(void) const override;
    [[nodiscard]] virtual size_t GetSectorSize(void) const override;
    [[nodiscard]] virtual bool ReadSectors(size_t sector, void* buff, size_t count) override;
    [[nodiscard]] virtual bool WriteSectors(size_t sector, const void* buff, size_t count) override;

    private:
    HBAPort* port;
    uint8_t* buffer;
    size_t sectors;
    size_t bytesPerSector;
};
bool InitAHCI(PCIHeader* header);

#endif
#endif