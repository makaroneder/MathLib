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

#ifndef TLSWrapper_H
#define TLSWrapper_H
#include "Protocol.hpp"
#include <TLS/TLS.hpp>

template <typename T>
struct TLSWrapper : Protocol {
    [[nodiscard]] virtual MathLib::String Read(MathLib::RWDevice& socket, const MathLib::String& host, const MathLib::String& path) const override {
        MathLib::TLS tls = socket;
        return tls.PerformHandshake(host) ? T().Read(tls, host, path) : "";
    }
};

#endif