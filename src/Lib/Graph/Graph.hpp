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

#ifndef MathLib_Graph_H
#define MathLib_Graph_H
#include "Path.hpp"
#include "EdgeDegree.hpp"

namespace MathLib {
    struct Graph : Printable {
        Graph(void);
        Graph(const Sequence<Edge>& edges);
        [[nodiscard]] Edge At(size_t edge) const;
        [[nodiscard]] Edge& At(size_t edge);
        [[nodiscard]] bool Add(const Edge& edge);
        [[nodiscard]] bool Add(const Path& path);
        [[nodiscard]] EdgeDegree GetDegree(size_t edge) const;
        [[nodiscard]] Array<Path> GetPaths(const Edge& edge) const;
        [[nodiscard]] Array<size_t> GetConnections(size_t edge, bool to) const;
        [[nodiscard]] Array<size_t> GetEdges(size_t edge, bool to) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        Array<Edge> edges;
    };
}

#endif