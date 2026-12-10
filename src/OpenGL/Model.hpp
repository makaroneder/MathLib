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

#ifndef Model_H
#define Model_H
#include "OpenGL.hpp"
#include <Interfaces/Sequence/Collection.hpp>

struct Model {
    Model(void);
    Model(const MathLib::Collection<float>& vertices, const MathLib::Sequence<size_t>& attributes);
    Model(const MathLib::Collection<uint32_t>& faces, const MathLib::Collection<float>& vertices, const MathLib::Sequence<size_t>& attributes);
    Model(const Model& other) = delete;
    Model(Model&& other);
    ~Model(void);
    Model& operator=(const Model& other) = delete;
    Model& operator=(Model&& other);
    void Bind(void) const;
    void Draw(OpenGLType mode) const;

    private:
    size_t vertexCount;
    uint32_t vao;
    uint32_t vbo;
    uint32_t ebo;
};

#endif