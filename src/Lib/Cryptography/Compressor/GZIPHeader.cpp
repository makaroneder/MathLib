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

#include "GZIPHeader.hpp"

namespace MathLib {
    GZIPHeader::GZIPHeader(void) : signature(0), compressionMethod(), text(false), crc16(false), extraData(false), name(false), comment(false), reserved(0), time(0), extraFlags(), os(OperatingSystem::Unknown) {}
    GZIPHeader::GZIPHeader(bool text, bool crc16, bool extraData, bool name, bool comment, ExtraFlags extraFlags, OperatingSystem os) : signature(expectedSignature), compressionMethod(CompressionMethod::Deflate), text(text), crc16(crc16), extraData(extraData), name(name), comment(comment), reserved(0), time(0), extraFlags(extraFlags), os(os) {}
    bool GZIPHeader::IsValid(void) const {
        return signature == expectedSignature;
    }
}