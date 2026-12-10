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

#ifndef Bencode_H
#define Bencode_H
#include <Interfaces/Saveable.hpp>

struct Bencode;
struct Bencode : MathLib::Comparable<Bencode>, MathLib::Saveable, MathLib::Printable {
    enum class Type : uint8_t {
        End,
        Number,
        String,
        List,
        Dictionary,
    };
    MathLib::String value;
    MathLib::Array<Bencode> children;
    Type type;

    Bencode(void);
    Bencode(const MathLib::Sequence<char>& value, bool number);
    Bencode(const MathLib::Sequence<Bencode>& children, bool list);
    [[nodiscard]] virtual bool Save(MathLib::Writable& file) const override;
    [[nodiscard]] virtual bool Load(MathLib::Readable& file) override;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] virtual bool Equals(const Bencode& other) const override;
};

#endif