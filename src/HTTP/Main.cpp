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

#include "HTTPRequest.hpp"
#include "HTTPResponse.hpp"
#include <Libc/HostSocket.hpp>
#include <FileSystem/FileSystem.hpp>
#include <iostream>

MathLib::Array<HTTPHeader> resources = MathLib::MakeArray<HTTPHeader>(
    HTTPHeader("/"_M, "<h1>Amongus</h1>"_M)
);
[[nodiscard]] HTTPHeader* GetResource(const MathLib::Sequence<char>& name) {
    for (HTTPHeader& resource : resources)
        if (resource.name == name) return &resource;
    return nullptr;
}
void Main(int argc, char** argv, MathLib::FileSystem&) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <port>");
    MathLib::HostSocket server = MathLib::HostSocket(true);
    if (!server.Bind(atoi(argv[1]))) MathLib::Panic("Failed to bind socket to local address");
    std::cout << "Waiting for a client to connect on http://localhost:" << argv[1] << std::endl;
    MathLib::HostSocket* client = server.GetConnection();
    if (!client) MathLib::Panic("Failed to get client connection");
    while (true) {
        char buff[1025] = { '\0', };
        if (!client->ReadSizedBuffer(buff, 1024)) {
            delete client;
            MathLib::Panic("Failed to read data from client");
        }
        MathLib::String msg = MathLib::String(buff);
        HTTPRequest request = HTTPRequest(msg);
        std::cout << request << std::endl;
        HTTPResponse response;
        if (request.method == "GET") {
            HTTPHeader* resource = GetResource(request.target);
            response = resource ? HTTPResponse::FromHTML(resource->value) : HTTPResponse::FromStatus(HTTPStatus::NotFound, request.target + " does not exist");
        }
        else if (request.method == "HEAD") {
            HTTPHeader* resource = GetResource(request.target);
            if (resource != nullptr) {
                response = HTTPResponse::FromHTML(resource->value);
                response.body = "";
            }
            else response = HTTPResponse::FromStatus(HTTPStatus::NotFound, request.target + " does not exist");
        }
        else if (request.method == "OPTIONS") {
            response = HTTPResponse::FromStatus(HTTPStatus::NoContent, "OK"_M);
            if (!response.headers.Add(HTTPHeader("Allow"_M, "OPTIONS, GET, HEAD"_M))) {
                delete client;
                MathLib::Panic("Failed to add resonse header");
            }
        }
        else response = HTTPResponse::FromStatus(HTTPStatus::NotImplemented, "Unknown request: "_M + request.method);
        std::cout << response << std::flush;
        if (!client->Puts(response.GetRaw())) {
            delete client;
            MathLib::Panic("Failed to write data to client");
        }
    }
    delete client;
}