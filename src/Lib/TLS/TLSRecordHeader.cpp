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

#include "TLSRecordHeader.hpp"

namespace MathLib {
    TLSRecordHeader::TLSRecordHeader(void) : type(), version(0), size(0) {}
    TLSRecordHeader::TLSRecordHeader(Type type, uint16_t version, uint16_t size) : type(type), version(version), size(size) {}
}