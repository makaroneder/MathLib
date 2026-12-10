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

#include "FATFile.hpp"

namespace MathLib {
    FATFile::FATFile(void) {}
    FATFile::FATFile(uint32_t cluster, uint32_t size, bool write) : cluster(cluster), size(size), write(write), free(false) {}
    bool FATFile::operator==(const FATFile& other) const {
        return cluster == other.cluster && size == other.size && write == other.write && free == other.free;
    }
    bool FATFile::operator!=(const FATFile& other) const {
        return !(*this == other);
    }
}