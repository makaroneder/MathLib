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

#ifndef MathLib_Graph_Path_H
#define MathLib_Graph_Path_H
#include "Edge.hpp"

namespace MathLib {
    struct Path : Collection<size_t>, Printable {
        Path(void);
        Path(const Sequence<size_t>& vertices);
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual bool Add(const size_t& value) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual size_t* GetValue(void) override;
        [[nodiscard]] virtual const size_t* GetValue(void) const override;
        [[nodiscard]] size_t GetEnd(void) const;
        [[nodiscard]] Edge GetEdge(void) const;
        [[nodiscard]] bool IsCyclic(void) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        Array<size_t> vertices;
    };
}

#endif