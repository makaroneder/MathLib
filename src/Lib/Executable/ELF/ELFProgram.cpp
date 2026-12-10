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

#include "ELFProgram.hpp"

namespace MathLib {
    ELFProgram::ELFProgram(void) : header(), data() {}
    ELFProgram::ELFProgram(const ELFProgramHeader& header, const Array<uint8_t>& data) : header(header), data(data) {}
    String ELFProgram::ToString(const Sequence<char>& padding) const {
        return Formatter<ELFProgramHeader>::ToString(header, padding);
    }
    bool ELFProgram::Equals(const ELFProgram& other) const {
        return header == other.header && data == other.data;
    }
}