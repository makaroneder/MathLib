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

#include <Image/SaveableImageFromVideo.hpp>
#include <Image/Aseprite/Aseprite.hpp>
#include <WindowManager.hpp>
#include <DummyRenderer.hpp>
#include <Image/TGA/TGA.hpp>
#include <Image/PNG/PNG.hpp>
#include <Image/PPM/P6.hpp>
#include <CommandLine.hpp>
#include <Defer.hpp>
#include <iostream>

[[nodiscard]] bool SetImageInterface(MathLib::Renderer& renderer, const MathLib::Sequence<char>& type) {
    if (type == "P6"_M) return renderer.SetImage<MathLib::P6>();
    else if (type == "TGA"_M) return renderer.SetImage<MathLib::TGA>();
    else if (type == "PNG"_M) return renderer.SetImage<MathLib::PNG>();
    else if (type == "Aseprite"_M) return renderer.SetImage<MathLib::SaveableImageFromVideo>(new MathLib::Aseprite(), 0);
    else return false;
}
void Main(int argc, char** argv, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager) {
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Image converter", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    MathLib::DummyRenderer dummyRenderer = MathLib::DummyRenderer(0, 0);
    const MathLib::CommandLine cmdLine = MathLib::CommandLine(argc, (const char**)argv);
    if (!SetImageInterface(dummyRenderer, cmdLine.GetEntry("inputType"_M).Get("No input type specified"))) MathLib::Panic("Invalid inputType");
    if (!dummyRenderer.LoadFromPath(fs, cmdLine.GetEntry("input"_M).Get("No input specified"))) MathLib::Panic("Failed to load image data");
    if (!SetImageInterface(dummyRenderer, cmdLine.GetEntry("outputType"_M).Get("No output type specified"))) MathLib::Panic("Invalid outputType");
    if (!dummyRenderer.SaveFromPath(fs, cmdLine.GetEntry("output"_M).Get("No output specified"))) MathLib::Panic("Failed to save image data");
    if (!renderer->DrawImage<MathLib::num_t>(dummyRenderer, MathLib::CreateVector<MathLib::num_t>(0, 0, 0))) MathLib::Panic("Failed to render image");
    while (renderer->GetEvent().type != MathLib::Event::Type::Quit)
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
}