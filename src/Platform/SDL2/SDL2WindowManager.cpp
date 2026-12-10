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

#include "SDL2WindowManager.hpp"
#include "SDL2Renderer.hpp"

SDL2WindowManager::SDL2WindowManager(void) {
    if (SDL_Init(SDL_INIT_VIDEO)) MathLib::Panic(SDL_GetError());
}
SDL2WindowManager::~SDL2WindowManager(void) {
    SDL_Quit();
}
MathLib::Renderer* SDL2WindowManager::MakeRenderer(const MathLib::String& title, size_t width, size_t height) {
    return new SDL2Renderer(title, width, height);
}