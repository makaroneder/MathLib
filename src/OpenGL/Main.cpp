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

#include "GLFW.hpp"
#include "Model.hpp"
#include "Texture.hpp"
#include "GLSLProgram.hpp"
#include <Typedefs.hpp>
#include <Math/Matrix4x4.hpp>
#include <Math/Trigonometry.hpp>
#include <3D/QuakeMDL/QuakeMDL.hpp>
#include <Interfaces/Sequence/VariadicSequence.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem& fs) {
    GLFW glfw;
    GLFWWindow window = glfw.MakeWindow("OpenGL", 800, 800);
    GLSLProgram program = MathLib::MakeArray<size_t>(
        MakeShader(fs.Open("src/OpenGL/Shaders/Default/Vertex.glsl"_M, MathLib::OpenMode::Read).ReadUntil('\0').GetValue(), GL_VERTEX_SHADER),
        MakeShader(fs.Open("src/OpenGL/Shaders/Default/Fragment.glsl"_M, MathLib::OpenMode::Read).ReadUntil('\0').GetValue(), GL_FRAGMENT_SHADER)
    );
    MathLib::quakeMDLPalette = fs.Open("Data/OpenGL/Palette.lmp"_M, MathLib::OpenMode::Read).ReadAll<uint8_t>();
    MathLib::QuakeMDL quakeMDL;
    if (!quakeMDL.LoadFromPath(fs, "Data/OpenGL/Soldier.mdl"_M)) MathLib::Panic("Failed to load quake model");

    const size_t frame = 13;
    MathLib::Array<float> vertexBuffer;
    const size_t size = quakeMDL.frames.At(frame).meshes.At(0).vertices.GetSize();
    vertexBuffer = size * 5;
    for (size_t i = 0; i < size; i++) {
        vertexBuffer.AtUnsafe(i * 5 + 0) = quakeMDL.frames.At(frame).meshes.At(0).vertices.AtUnsafe(i).position.x;
        vertexBuffer.AtUnsafe(i * 5 + 1) = quakeMDL.frames.At(frame).meshes.At(0).vertices.AtUnsafe(i).position.y;
        vertexBuffer.AtUnsafe(i * 5 + 2) = quakeMDL.frames.At(frame).meshes.At(0).vertices.AtUnsafe(i).position.z;

        vertexBuffer.AtUnsafe(i * 5 + 3) = quakeMDL.frames.At(frame).meshes.At(0).vertices.AtUnsafe(i).texturePosition.x;
        vertexBuffer.AtUnsafe(i * 5 + 4) = quakeMDL.frames.At(frame).meshes.At(0).vertices.AtUnsafe(i).texturePosition.y;
    }
    Model model = Model(quakeMDL.frames.At(frame).meshes.At(0).triangles, vertexBuffer, MathLib::VariadicSequence<size_t, 3, 2>());
    Texture texture = Texture(quakeMDL.frames.At(frame).meshes.At(0).textures.At(0), 0);

    float prevTime = glfwGetTime();
    while (window.IsRunning()) {
        const float time = glfwGetTime();
        const float deltaTime = time - prevTime;
        std::cout << 1 / deltaTime << std::endl;
        prevTime = time;

        const MathLib::Matrix4x4 transform = MathLib::Rotate(-MathLib::pi / 2, 0, time);
        const MathLib::Matrix4x4 camera = MathLib::Transalate(0, 0, -70);
        const MathLib::Matrix4x4 projection = MathLib::MakePerspectiveMatrix(MathLib::pi * 45 / 180, window.GetAspectRatio(), 0.1, 100);
        program.SetUniform<MathLib::Matrix4x4>("transform", transform);
        program.SetUniform<MathLib::Matrix4x4>("camera", camera);
        program.SetUniform<MathLib::Matrix4x4>("projection", projection);

        window.Clear(0.2, 0.3, 0.3, 1);
        model.Draw(GL_TRIANGLES);
        window.SwapBuffers();
        glfw.PollEvents();
    }
}