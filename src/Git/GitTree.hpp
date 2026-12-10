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

#ifndef GitTree_H
#define GitTree_H
#include <Interfaces/Sequence/ByteArray.hpp>
#include <Interfaces/Dictionary.hpp>
#include <Interfaces/Saveable.hpp>

struct GitTree : MathLib::Saveable, MathLib::Printable {
    static constexpr const char* treeStart = "tree ";
    static constexpr const char* fileMode = "100644 ";
    MathLib::Dictionary<MathLib::String, MathLib::String> elements;

    [[nodiscard]] MathLib::String GetHash(void) const;
    [[nodiscard]] virtual bool Save(MathLib::Writable& file) const override;
    [[nodiscard]] virtual bool Load(MathLib::Readable& file) override;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;

    private:
    [[nodiscard]] MathLib::ByteArray SaveInternal(void) const;
};

#endif