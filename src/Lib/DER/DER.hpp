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

#ifndef MathLib_DER_H
#define MathLib_DER_H
#include "DERTerm.hpp"
#include "../Interfaces/Readable.hpp"

namespace MathLib {
    [[nodiscard]] bool ParseDER(DERTerm& certificate, Readable& certificateData);
    [[nodiscard]] bool ParseDERFromSequence(DERTerm& certificate, const Sequence<uint8_t>& certificateData);
    [[nodiscard]] bool ParseDERFromPEM(DERTerm& certificate, const String& data, const String& label, size_t offset);
    [[nodiscard]] Array<uint8_t> DecodePEM(const String& data, const String& label, size_t offset);
}

#endif