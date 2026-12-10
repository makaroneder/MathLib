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

#include "CountedReadable.hpp"

namespace MathLib {
    CountedReadable::CountedReadable(Readable& base) : base(base), read(0) {}
    size_t CountedReadable::ReadSizedBuffer(void* buffer, size_t size) {
        const size_t ret = base.ReadSizedBuffer(buffer, size);
        read += ret;
        return ret;
    }
    bool CountedReadable::Skip(size_t size) {
        if (!base.Skip(size)) return false;
        read += size;
        return true;
    }
    size_t CountedReadable::GetReadBytes(void) const {
        return read;
    }
    void CountedReadable::ResetReadBytes(void) {
        read = 0;
    }
}