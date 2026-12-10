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

#ifndef SDL2Renderer_H
#define SDL2Renderer_H
#define SDL_MAIN_HANDLED
#include <Renderer.hpp>
#include <SDL2/SDL.h>

struct SDL2Renderer : MathLib::Renderer {
    SDL2Renderer(const MathLib::String& title, size_t width, size_t height);
    virtual ~SDL2Renderer(void) override;
    [[nodiscard]] virtual bool Update(void) override;
    [[nodiscard]] virtual MathLib::Event GetEvent(void) override;

    private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
};

#endif