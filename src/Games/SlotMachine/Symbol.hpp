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

#ifndef Symbol_H
#define Symbol_H
#include <Geometry/WavefrontObject.hpp>

struct Symbol : MathLib::WavefrontObject<MathLib::num_t> {
    MathLib::String name;
    MathLib::Array<size_t> multiplier;

    Symbol(MathLib::FileSystem& fileSystem, const MathLib::Sequence<char>& path, const MathLib::Sequence<char>& name, const MathLib::Sequence<size_t>& multiplier);
    [[nodiscard]] bool operator==(const Symbol& other) const;
};

#endif