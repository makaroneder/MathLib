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

#ifndef MathLib_CSV_H
#define MathLib_CSV_H
#include "Interfaces/Printable.hpp"

namespace MathLib {
    struct CSV : Printable {
        CSV(void);
        CSV(const Sequence<char>& str);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] size_t GetHeight(void) const;
        [[nodiscard]] size_t GetWidth(size_t y) const;
        [[nodiscard]] size_t GetMaxWidth(void) const;
        [[nodiscard]] size_t GetKeyIndex(const Sequence<char>& key) const;
        [[nodiscard]] CSV Reduce(const Sequence<String>& fields) const;
        [[nodiscard]] String At(size_t x, size_t y) const;
        [[nodiscard]] String& At(size_t x, size_t y);

        private:
        Array<Array<String>> data;
    };
}

#endif