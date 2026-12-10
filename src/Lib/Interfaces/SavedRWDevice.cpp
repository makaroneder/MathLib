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

#include "SavedRWDevice.hpp"

namespace MathLib {
    SavedRWDevice::SavedRWDevice(RWDevice& base, Writable& save) : base(base), save(save) {}
    size_t SavedRWDevice::ReadSizedBuffer(void* buffer, size_t size) {
        const size_t tmp = base.ReadSizedBuffer(buffer, size);
        return Min<size_t>(tmp, save.WriteSizedBuffer(buffer, tmp));
    }
    size_t SavedRWDevice::WriteSizedBuffer(const void* buffer, size_t size) {
        const size_t tmp = base.WriteSizedBuffer(buffer, size);
        return Min<size_t>(tmp, save.WriteSizedBuffer(buffer, tmp));
    }
    bool SavedRWDevice::Skip(size_t size) {
        return DefaultSkip(size);
    }
}