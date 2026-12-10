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

#include "Model.hpp"

namespace MathLib {
    Model::Model(void) : meshes() {}
    Model::Model(const Mesh& mesh) : meshes(MakeArray<Mesh>(mesh)) {}
    Model::Model(const Array<Mesh>& meshes) : meshes(meshes) {}
    bool Model::Equals(const Model& other) const {
        return meshes == other.meshes;
    }
    void Model::Draw(Renderer& renderer, uint32_t color) const {
        for (const Mesh& mesh : meshes) mesh.Draw(renderer, color);
    }
    Array<Vertex> Model::ToTriangles(void) const {
        Array<Vertex> ret;
        for (const Mesh& mesh : meshes) ret += mesh.ToTriangles();
        return ret;
    }
}