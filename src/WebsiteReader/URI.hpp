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

#ifndef URI_H
#define URI_H
#include <Interfaces/Printable.hpp>

struct URI : MathLib::Printable {
    MathLib::String scheme;
    MathLib::String userInfo;
    MathLib::String host;
    MathLib::String path;
    MathLib::String query;
    MathLib::String fragment;
    size_t port;

    URI(void);
    URI(const MathLib::Sequence<char>& str);
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
};

#endif