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

#ifndef GLSLProgram_H
#define GLSLProgram_H
#include "OpenGL.hpp"
#include <Typedefs.hpp>

struct GLSLProgram {
    GLSLProgram(const MathLib::Sequence<size_t>& shaders);
    ~GLSLProgram(void);
    void Bind(void) const;
    template <typename T>
    void SetUniform(const char* name, const T& value);

    private:
    size_t GetUniformLocation(const char* name);

    size_t program;
};
size_t MakeShader(const char* str, OpenGLType type);

#endif