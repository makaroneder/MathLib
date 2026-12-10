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

#include "SectorByteDevice.hpp"

namespace MathLib {
    size_t SectorByteDevice::ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) {
        const size_t sectorSize = GetSectorSize();
        const size_t start = position % sectorSize;
        const size_t count = size / sectorSize + (size % sectorSize != 0) + (start != 0);
        uint8_t tmp[count * sectorSize];
        if (!ReadSectors(position / sectorSize, tmp, count)) return false;
        uint8_t* buff8 = (uint8_t*)buffer;
        for (size_t i = 0; i < size; i++) buff8[i] = tmp[i + start];
        return size;
    }
    size_t SectorByteDevice::WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) {
        const size_t sectorSize = GetSectorSize();
        const size_t start = position % sectorSize;
        const size_t count = size / sectorSize + (size % sectorSize != 0) + (start != 0);
        uint8_t tmp[count * sectorSize];
        if (!ReadSectors(position / sectorSize, tmp, count)) return false;
        const uint8_t* buff8 = (const uint8_t*)buffer;
        for (size_t i = 0; i < size; i++) tmp[i + start] = buff8[i];
        if (!WriteSectors(position / sectorSize, tmp, count)) return false;
        return size;
    }
}