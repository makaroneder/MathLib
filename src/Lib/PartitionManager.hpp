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

#ifndef MathLib_PartitionManager_H
#define MathLib_PartitionManager_H
#include "Interval.hpp"
#include "Interfaces/ByteDevice.hpp"
#include "Interfaces/SubByteDevice.hpp"

namespace MathLib {
    struct PartitionManager : ByteDevice {
        PartitionManager(ByteDevice& base);
        [[nodiscard]] virtual Array<Interval<size_t>> GetPartitionRanges(void) const = 0;
        [[nodiscard]] Array<SubByteDevice*> GetPartitions(void);
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual size_t ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) override;

        protected:
        ByteDevice& base;
    };
}

#endif