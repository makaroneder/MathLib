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

#include <DynamicalSystem/LorenzSystem.hpp>
#include <FileSystem/FileSystem.hpp>
#include <WindowManager.hpp>
#include <Math/Modulo.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem&, MathLib::WindowManager& windowManager) {
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Chaos theory", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    const MathLib::matrix_t epsMatrix = MathLib::CreateVector<MathLib::num_t>(MathLib::eps, MathLib::eps, MathLib::eps);
    const MathLib::matrix_t startPos = MathLib::CreateVector<MathLib::num_t>(0, 1, 1.05);
    const MathLib::matrix_t params = MathLib::CreateVector<MathLib::num_t>(10, 28, 8.0 / 3);
    MathLib::LorenzSystem<MathLib::num_t> systems[] = {
        MathLib::LorenzSystem<MathLib::num_t>(startPos, 10, 28, 8.0 / 3),
        MathLib::LorenzSystem<MathLib::num_t>((startPos + epsMatrix) * 2, 11, 28, 8.0 / 3),
    };
    renderer->pointMultiplier = 10;
    const MathLib::num_t dt = 0.01;
    while (true) {
        const MathLib::matrix_t a = systems[0].Update(dt);
        const MathLib::matrix_t b = systems[1].Update(dt);
        renderer->SetPixel<MathLib::num_t>(a, 0xff0000ff);
        renderer->SetPixel<MathLib::num_t>(b, 0x00ff00ff);
        std::cout << (a - b).GetLength() << std::endl;
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        if (renderer->GetEvent().type == MathLib::Event::Type::Quit) break;
    }
}