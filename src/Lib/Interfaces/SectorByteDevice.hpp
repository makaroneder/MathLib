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

#ifndef MathLib_Interfaces_SectorByteDevice_H
#define MathLib_Interfaces_SectorByteDevice_H
#include "ByteDevice.hpp"

namespace MathLib {
    struct SectorByteDevice : ByteDevice {
        [[nodiscard]] virtual size_t GetSectorSize(void) const = 0;
        [[nodiscard]] virtual bool ReadSectors(size_t sector, void* buff, size_t count) = 0;
        [[nodiscard]] virtual bool WriteSectors(size_t sector, const void* buff, size_t count) = 0;
        [[nodiscard]] virtual size_t ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) override;
    };
}

#endif