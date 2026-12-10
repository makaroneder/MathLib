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

#include "LifeAutomaton.hpp"
#include <WindowManager.hpp>
#include <DummyRenderer.hpp>
#include <Defer.hpp>
#include <iostream>

void MakeGameOfLifeBlinker(LifeAutomaton& game, const MathLib::Matrix<size_t>& position) {
    game.Set(GetX(position) - 1, GetY(position), true);
    game.Set(GetX(position) + 0, GetY(position), true);
    game.Set(GetX(position) + 1, GetY(position), true);
}
void MakeGameOfLifeGlider(LifeAutomaton& game, const MathLib::Matrix<size_t>& position) {
    game.Set(GetX(position) + 1, GetY(position) - 1, true);
    game.Set(GetX(position) + 0, GetY(position) + 0, true);
    game.Set(GetX(position) + 0, GetY(position) + 1, true);
    game.Set(GetX(position) + 1, GetY(position) + 1, true);
    game.Set(GetX(position) + 2, GetY(position) + 1, true);
}
void Main(int, char**, MathLib::FileSystem&, MathLib::WindowManager& windowManager) {
    const size_t width = 50;
    const size_t height = 50;
    const size_t xMultiplier = 10;
    const size_t yMultiplier = 10;
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Game of life", width * xMultiplier, height * yMultiplier);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    LifeAutomaton game = LifeAutomaton(width, height, MathLib::String(LifeAutomaton::life));
    std::cout << game << std::endl;
    MakeGameOfLifeBlinker(game, MathLib::CreateVector<size_t>(width / 2 + 11, height / 2 - 15, 0));
    MakeGameOfLifeGlider(game, MathLib::CreateVector<size_t>(width / 2, height / 2, 0));
    bool pause = false;
    while (true) {
        if (!pause) {
            if (!renderer->CopyFromBuffer(game.ToImage(0x000000ff, UINT32_MAX).Resize(xMultiplier, yMultiplier))) MathLib::Panic("Failed to draw UI");
            game = game.Update();
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::KeyPressed && event.pressed) {
            switch (event.key) {
                case ' ': {
                    pause = !pause;
                    break;
                }
                default: break;
            }
        }
    }
}