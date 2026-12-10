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

#ifndef MathLib_Interfaces_Sequence_ExternString_H
#define MathLib_Interfaces_Sequence_ExternString_H
#include "Collection.hpp"

namespace MathLib {
    struct ExternString : Collection<char> {
        ExternString(char* buffer);
        [[nodiscard]] virtual bool Add(const char& chr) override;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual char* GetValue(void) override;
        [[nodiscard]] virtual const char* GetValue(void) const override;
        [[nodiscard]] virtual bool Reset(void) override;

        private:
        char* buffer;
    };
}

#endif