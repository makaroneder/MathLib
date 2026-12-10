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

#include "GLSLProgram.hpp"
#include <Math/Matrix4x4.hpp>

size_t MakeShader(const char* str, OpenGLType type) {
    const size_t shader = glCreateShader(type);
    glShaderSource(shader, 1, &str, nullptr);
    glCompileShader(shader);
    int status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (!status) {
        char buffer[512];
        glGetShaderInfoLog(shader, 512, nullptr, buffer);
        buffer[511] = '\0';
        MathLib::Panic(buffer);
    }
    return shader;
}
GLSLProgram::GLSLProgram(const MathLib::Sequence<size_t>& shaders) {
    const size_t size = shaders.GetSize();
    program = glCreateProgram();
    for (size_t i = 0; i < size; i++) glAttachShader(program, shaders.AtUnsafe(i));
    glLinkProgram(program);
    for (size_t i = 0; i < size; i++) glDeleteShader(shaders.AtUnsafe(i));
    int status;
    glGetProgramiv(program, GL_LINK_STATUS, &status);
    if (!status) {
        char buffer[512];
        glGetProgramInfoLog(program, 512, nullptr, buffer);
        buffer[511] = '\0';
        MathLib::Panic(buffer);
    }
    Bind();
}
GLSLProgram::~GLSLProgram(void) {
    glDeleteProgram(program);
}
void GLSLProgram::Bind(void) const {
    glUseProgram(program);
}
size_t GLSLProgram::GetUniformLocation(const char* name) {
    return glGetUniformLocation(program, name);
}
template <>
void GLSLProgram::SetUniform(const char* name, const int& value) {
    glUniform1i(GetUniformLocation(name), value); 
}
template <>
void GLSLProgram::SetUniform(const char* name, const MathLib::Matrix4x4& value) {
    glUniformMatrix4fv(GetUniformLocation(name), 1, true, value.data); 
}
template <>
void GLSLProgram::SetUniform(const char* name, const MathLib::Vector4& value) {
    glUniform4fv(GetUniformLocation(name), 1, value.data);
}