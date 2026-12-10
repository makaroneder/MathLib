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

#include "Rope.hpp"
#include <FileSystem/FileSystem.hpp>
#include <Physics/SIUnits.hpp>
#include <WindowManager.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem&, MathLib::WindowManager& windowManager) {
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Physics simulation", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    MathLib::Array<MathLib::matrix_t> points;
    for (MathLib::num_t i = 0; i <= 5; i += 0.1)
        if (!points.Add(MathLib::CreateVector<MathLib::num_t>(i, 3, 0))) MathLib::Panic("Failed to add point to the rope");
    Rope<MathLib::num_t> rope = Rope<MathLib::num_t>(MathLib::CreateVector<MathLib::num_t>(0, -9.81, 0), points);
    MathLib::Second<MathLib::num_t> prevTime = MathLib::Second<MathLib::num_t>(MathLib::GetTime());
    bool pause = false;
    while (true) {
        const MathLib::Second<MathLib::num_t> currTime = MathLib::Second<MathLib::num_t>(MathLib::GetTime());
        const MathLib::Second<MathLib::num_t> dt = currTime - prevTime;
        prevTime = currTime;
        if (!pause) rope.Update(dt);
        renderer->Fill(0);
        renderer->DrawShape<MathLib::num_t>(rope, MathLib::CreateVector<MathLib::num_t>(0, 0, 0), 0xff0000ff);
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::KeyPressed && event.pressed && event.key == ' ') pause = !pause;
    }
}