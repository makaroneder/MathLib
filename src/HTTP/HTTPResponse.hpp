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

#ifndef HTTPResponse_H
#define HTTPResponse_H
#include "HTTPHeader.hpp"
#include "HTTPStatus.hpp"

struct HTTPResponse : MathLib::Printable {
    HTTPResponse(const MathLib::Sequence<char>& str = ""_M);
    [[nodiscard]] static HTTPResponse FromStatus(HTTPStatus status, const MathLib::Sequence<char>& desc);
    [[nodiscard]] static HTTPResponse FromHTML(const MathLib::Sequence<char>& str);
    [[nodiscard]] MathLib::String GetRaw(void) const;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;

    MathLib::String version;
    MathLib::String status;
    MathLib::String description;
    MathLib::Array<HTTPHeader> headers;
    MathLib::String body;
};

#endif