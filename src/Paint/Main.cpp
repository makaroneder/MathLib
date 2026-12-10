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

#include <Allocator/RegionAllocator.hpp>
#include <FileSystem/FileSystem.hpp>
#include <WindowManager.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem&, MathLib::WindowManager& windowManager) {
    MathLib::allocator = new MathLib::RegionAllocator(MathLib::allocator, 1024 * 1024);
    if (!MathLib::allocator) MathLib::Panic("Failed to allocate allocator");
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Paint", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    renderer->Fill(0);
    const uint32_t colors[] = {
        UINT32_MAX,
        0x000000ff,
    };
    size_t color = 0;
    const MathLib::num_t radius = 0.05;
    MathLib::Matrix<size_t> position = MathLib::CreateVector<size_t>(SIZE_MAX, SIZE_MAX, SIZE_MAX);
    while (true) {
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::MousePressed) {
            switch (event.mouseButton) {
                case MathLib::Event::MouseButton::None: {
                    if (position != MathLib::CreateVector<size_t>(SIZE_MAX, SIZE_MAX, SIZE_MAX)) {
                        GetX(position) = event.mouseX;
                        GetY(position) = event.mouseY;
                    }
                    break;
                }
                case MathLib::Event::MouseButton::Left: {
                    if (event.pressed) {
                        GetX(position) = event.mouseX;
                        GetY(position) = event.mouseY;
                    }
                    else position = MathLib::CreateVector<size_t>(SIZE_MAX, SIZE_MAX, SIZE_MAX);
                    break;
                }
                case MathLib::Event::MouseButton::Right: {
                    if (event.pressed) color = (color + 1) % SizeOfArray(colors);
                    break;
                }
                default: break;
            }
        }
        if (position != MathLib::CreateVector<size_t>(SIZE_MAX, SIZE_MAX, SIZE_MAX))
            renderer->FillCircle2D<MathLib::num_t>(renderer->IndexToPosition<MathLib::num_t>(GetX(position), GetY(position)), radius, colors[color]);
    }
    delete MathLib::allocator;
}