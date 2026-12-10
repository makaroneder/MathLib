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

#ifndef Protocol_H
#define Protocol_H
#include <Interfaces/RWDevice.hpp>

struct Protocol : MathLib::Allocatable {
    [[nodiscard]] virtual MathLib::String GetScheme(void) const = 0;
    [[nodiscard]] virtual size_t GetDefaultPort(void) const = 0;
    [[nodiscard]] virtual MathLib::String Read(MathLib::RWDevice& socket, const MathLib::String& host, const MathLib::String& path) const = 0;
};

#endif