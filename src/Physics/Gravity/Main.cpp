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

#include "Body.hpp"
#include <FileSystem/FileSystem.hpp>
#include <WindowManager.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem&, MathLib::WindowManager& windowManager) {
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Gravity simulation", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    MathLib::num_t prevTime = MathLib::GetTime();
    Body bodies[] = {
        Body(Vector2(0, 1), Vector2(1, 0), 1),
        Body(Vector2(-1, 0), Vector2(0, 1), 2),
    };
    const size_t bodyCount = SizeOfArray(bodies);
    bool run = true;
    while (true) {
        const MathLib::num_t currTime = MathLib::GetTime();
        const MathLib::num_t dt = currTime - prevTime;
        prevTime = currTime;
        std::cout << 1 / dt << std::endl;
        if (run) {
            for (size_t i = 0; i < bodyCount; i++) bodies[i].Move(dt);
            for (size_t i = 0; i < bodyCount - 1; i++)
            for (size_t j = i + 1; j < bodyCount; j++) bodies[i].Update(bodies[j], dt);
            renderer->Fill(0);
            for (size_t i = 0; i < bodyCount; i++) bodies[i].Draw(*renderer, 0xff0000ff);
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        if (event.type == MathLib::Event::Type::KeyPressed && event.key == ' ' && event.pressed) run = !run;
    }
}