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

#include "SubByteDevice.hpp"

namespace MathLib {
    SubByteDevice::SubByteDevice(ByteDevice& base, const Interval<size_t>& range) : base(base), range(range) {}
    size_t SubByteDevice::GetSize(void) const {
        return range.GetSize();
    }
    size_t SubByteDevice::ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) {
        return base.ReadPositionedSizedBuffer(buffer, position + size >= GetSize() ? GetSize() - position : size, position + range.GetMin());
    }
    size_t SubByteDevice::WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) {
        return base.WritePositionedSizedBuffer(buffer, position + size >= GetSize() ? GetSize() - position : size, position + range.GetMin());
    }
}