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

#include "GLFWWindow.hpp"
#include "OpenGL.hpp"
#include <Typedefs.hpp>

void OnGLFWWindowResize(GLFWwindow* window, int width, int height) {
    ((GLFWWindow*)glfwGetWindowUserPointer(window))->Resize(width, height);
}
GLFWWindow::GLFWWindow(const char* title, int width, int height) : window(glfwCreateWindow(width, height, title, nullptr, nullptr)) {
    if (!window) MathLib::Panic("Failed to create GLFW window");
    Bind();
    glfwSetWindowUserPointer(window, this);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(true);
    glDepthFunc(GL_LESS);
    glfwSetFramebufferSizeCallback(window, &OnGLFWWindowResize);
    Resize(width, height);
}
GLFWWindow::~GLFWWindow(void) {
    glfwDestroyWindow(window);
}
void GLFWWindow::Bind(void) const {
    glfwMakeContextCurrent(window);
}
bool GLFWWindow::IsRunning(void) const {
    return !glfwWindowShouldClose(window);
}
float GLFWWindow::GetAspectRatio(void) const {
    int width = 0;
    int height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    return (float)width / height;
}
void GLFWWindow::SwapBuffers(void) {
    glfwSwapBuffers(window);
}
void GLFWWindow::Clear(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void GLFWWindow::Resize(int width, int height) {
    glViewport(0, 0, width, height);
}