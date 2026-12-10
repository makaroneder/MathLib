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

#ifndef ModelGenerator_H
#define ModelGenerator_H
#include <Math/Vector4.hpp>

struct ModelGenerator {
    MathLib::WritableSequence<MathLib::Vector4>& vertices;
    MathLib::WritableSequence<size_t>& faces;
    MathLib::Vector4 dx;
    MathLib::Vector4 dy;
    MathLib::Vector4 dz;
    MathLib::Vector4 dw;

    ModelGenerator(MathLib::WritableSequence<MathLib::Vector4>& vertices, MathLib::WritableSequence<size_t>& faces, const MathLib::Vector4& dx, const MathLib::Vector4& dy, const MathLib::Vector4& dz, const MathLib::Vector4& dw);
    [[nodiscard]] ModelGenerator Rotate(float x, float y, float z) const;
    [[nodiscard]] size_t Vertex(const MathLib::Vector4& vertex);
    [[nodiscard]] bool Face(size_t a, size_t b, size_t c);
    [[nodiscard]] bool Quad(size_t a, size_t b, size_t c, size_t d);
    [[nodiscard]] bool IsoscelesTriangle(const MathLib::Vector4& center, float size, float base);
    [[nodiscard]] bool PrismWithIsoscelesTriangleBase(const MathLib::Vector4& center, float triangleSize, float triangleBase, float size);
};

#endif