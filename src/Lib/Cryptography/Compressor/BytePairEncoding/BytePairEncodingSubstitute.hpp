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

#ifndef MathLib_Cryptography_Compressor_BytePairEncoding_Substitute_H
#define MathLib_Cryptography_Compressor_BytePairEncoding_Substitute_H
#include "../../../Interfaces/Saveable.hpp"

namespace MathLib {
    struct BytePairEncodingSubstitute : Saveable, Printable {
        size_t name;
        size_t a;
        size_t b;

        BytePairEncodingSubstitute(void);
        BytePairEncodingSubstitute(size_t name, size_t a, size_t b);
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const BytePairEncodingSubstitute& other) const;
        [[nodiscard]] bool operator!=(const BytePairEncodingSubstitute& other) const;
    };
}

#endif