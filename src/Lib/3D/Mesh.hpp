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

#ifndef MathLib_3D_Mesh_H
#define MathLib_3D_Mesh_H
#include "Vertex.hpp"
#include "../Renderer.hpp"

namespace MathLib {
    struct Mesh;
    struct Mesh : Comparable<Mesh> {
        Array<Array<uint32_t>> polygons;
        Array<uint32_t> triangles;
        Array<Vertex> vertices;
        Array<Image> textures;
        uint8_t polygon;

        Mesh(void);
        Mesh(uint8_t polygon, const Array<Vertex>& vertices, const Array<Image>& textures);
        Mesh(const Array<uint32_t>& triangles, const Array<Vertex>& vertices, const Array<Image>& textures);
        Mesh(const Array<Array<uint32_t>>& polygons, const Array<uint32_t>& triangles, const Array<Vertex>& vertices, const Array<Image>& textures);
        [[nodiscard]] virtual bool Equals(const Mesh& other) const override;
        void Draw(Renderer& renderer, uint32_t color) const;
        [[nodiscard]] Array<Vertex> ToTriangles(void) const;
    };
}

#endif