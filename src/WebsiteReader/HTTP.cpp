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

#include "HTTP.hpp"

MathLib::String HTTP::GetScheme(void) const {
    return "http";
}
size_t HTTP::GetDefaultPort(void) const {
    return 80;
}
MathLib::String HTTP::Read(MathLib::RWDevice& socket, const MathLib::String& host, const MathLib::String& path) const {
    if (!socket.Puts("GET "_M + (path.IsEmpty() ? "/" : path) + " HTTP/1.1\r\nHost: "_M + host + "\r\nConnection: close\r\n\r\n")) MathLib::Panic("Failed to send GET request");
    return socket.ReadUntil('\0');
}