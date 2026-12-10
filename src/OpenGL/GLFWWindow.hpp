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

#ifndef GLFWWindow_H
#define GLFWWindow_H
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

struct GLFW;
struct GLFWWindow {
    friend GLFW;
    ~GLFWWindow(void);
    void Bind(void) const;
    [[nodiscard]] bool IsRunning(void) const;
    [[nodiscard]] float GetAspectRatio(void) const;
    void SwapBuffers(void);
    void Clear(float r, float g, float b, float a);
    void Resize(int width, int height);

    private:
    GLFWWindow(const char* title, int width, int height);

    GLFWwindow* window;
};

#endif