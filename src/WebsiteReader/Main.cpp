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

#include "URI.hpp"
#include "HTTPS.hpp"
#include <FileSystem/FileSystem.hpp>
#include <Libc/HostSocket.hpp>
#include <TLS/TLS.hpp>
#include <Logger.hpp>
#include <Defer.hpp>

void Main(int argc, char** argv, MathLib::FileSystem&) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <url>");
    const URI uri = MathLib::String(argv[1]);
    const Protocol* const protocols[] = {
        new HTTP(), new HTTPS(),
    };
    defer(for (const Protocol* const& protocol : protocols) delete protocol);
    size_t protocol = SIZE_MAX;
    for (size_t i = 0; i < SizeOfArray(protocols); i++) {
        if (protocols[i]->GetScheme() != uri.scheme) continue;
        protocol = i;
        break;
    }
    if (protocol == SIZE_MAX) MathLib::Panic("Unknown protocol specified");
    MathLib::HostSocket socket = true;
    if (!socket.ConnectToHost(uri.host, uri.port == SIZE_MAX ? protocols[protocol]->GetDefaultPort() : uri.port)) MathLib::Panic("Failed to connect to website");
    LogString(protocols[protocol]->Read(socket, uri.host, uri.path));
}