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
#include "OpenGL.hpp"
#include <Typedefs.hpp>

GLFW::GLFW(void) {
    if (!glfwInit()) MathLib::Panic("Failed to initialize GLFW");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    glbinding::Binding::initialize();
}
GLFW::~GLFW(void) {
    glfwTerminate();
}
GLFWWindow GLFW::MakeWindow(const char* title, int width, int height) {
    return GLFWWindow(title, width, height);
}
void GLFW::PollEvents(void) {
    glfwPollEvents();
}