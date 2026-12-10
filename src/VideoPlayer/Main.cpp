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

#include <Image/Aseprite/Aseprite.hpp>
#include <Image/Animation.hpp>
#include <WindowManager.hpp>
#include <CommandLine.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int argc, char** argv, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager) {
    const MathLib::CommandLine cmdLine = MathLib::CommandLine(argc, (const char**)argv);
    const size_t width = MathLib::StringToNumber(cmdLine.GetEntry("width"_M).Get("No width specified"));
    const size_t height = MathLib::StringToNumber(cmdLine.GetEntry("height"_M).Get("No height specified"));
    const MathLib::num_t speed = MathLib::StringToNumber(cmdLine.GetEntry("speed"_M).Get("No speed specified"));
    const MathLib::num_t skipDuration = MathLib::StringToNumber(cmdLine.GetEntry("skipDuration"_M).Get("No skip duration specified"));
    const size_t multX = MathLib::StringToNumber(cmdLine.GetEntry("multX"_M).Get("No X multiplier specified"));
    const size_t multY = MathLib::StringToNumber(cmdLine.GetEntry("multY"_M).Get("No Y multiplier specified"));
    const MathLib::String path = cmdLine.GetEntry("path"_M).Get("No path specified");

    const size_t centerX = width / 2;
    const size_t centerY = height / 2;
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Video player", width, height);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    MathLib::Aseprite video;
    if (!video.LoadFromPath(fs, path)) MathLib::Panic("Failed to load video");
    video.Resize(multX, multY);
    MathLib::Animation animation = &video;
    MathLib::num_t prevTime = MathLib::GetTime();
    bool running = true;
    while (true) {
        const MathLib::num_t time = MathLib::GetTime();
        const MathLib::num_t deltaTime = time - prevTime;
        prevTime = time;
        std::cout << "FPS: " << 1 / deltaTime << std::endl;
        if (running) animation.Update(deltaTime * speed);
        renderer->Fill(0);
        animation.Draw(*renderer, centerX, centerY);
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::KeyPressed && event.pressed) {
            switch (event.key) {
                case ' ': {
                    running = !running;
                    break;
                }
                case 'a': {
                    animation.Reverse(skipDuration);
                    break;
                }
                case 'd': {
                    animation.Update(skipDuration);
                    break;
                }
                default: break;
            }
        }
    }
}