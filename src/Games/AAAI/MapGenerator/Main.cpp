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

#include "../Shared/Map.hpp"
#include <Image/Aseprite/Aseprite.hpp>
#include <Interfaces/Dictionary.hpp>
#include <FileSystem/Directory.hpp>
#include <WindowManager.hpp>
#include <Font/PSF1.hpp>
#include <Defer.hpp>
#include <Grid.hpp>
#include <JSON.hpp>
#include <iostream>

MathLib::Array<MathLib::String> GetFileList(MathLib::FileSystem& fs) {
    const MathLib::Array<MathLib::FileInfo> fileInfos = fs.ReadDirectory(""_M);
    MathLib::Array<MathLib::String> fileList;
    for (const MathLib::FileInfo& fileInfo : fileInfos) {
        if (fileInfo.type != MathLib::FileInfo::Type::File) continue;
        if (!fileInfo.path.EndsWith(".aseprite"_M)) continue;
        if (!fileList.Add(fileInfo.path)) MathLib::Panic("Failed to read directory");
    }
    return fileList;
}
void DrawTextureSelecion(size_t i, size_t currentFile, size_t& dy, size_t& x, size_t& y, MathLib::Renderer& renderer, MathLib::FileSystem& fs, const MathLib::Array<MathLib::String>& fileList, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures) {
    const MathLib::Image texture = LoadTexture(fileList.AtUnsafe(i), fs, cachedTextures).AtUnsafe(0);
    renderer.DrawImage(texture, x + texture.GetWidth() / 2, y + texture.GetHeight() / 2);
    const uint32_t color = i == currentFile ? 0xffff00ff : UINT32_MAX;
    renderer.DrawLinePararellToOX(x, x + texture.GetWidth(), y, color);
    renderer.DrawLinePararellToOX(x, x + texture.GetWidth(), y + texture.GetHeight(), color);
    renderer.DrawLinePararellToOY(y, y + texture.GetHeight(), x, color);
    renderer.DrawLinePararellToOY(y, y + texture.GetHeight(), x + texture.GetWidth(), color);
    x += texture.GetWidth();
    if (dy < texture.GetHeight()) dy = texture.GetHeight();
    if (x < renderer.GetWidth()) return;
    x = 0;
    y += dy;
    dy = 0;
}
void FindBlock(const ssize_t x, const ssize_t y, const MathLib::Array<Block>& blocks, size_t& block, size_t& free) {
    for (size_t i = 0; i < blocks.GetSize(); i++) {
        if (blocks.AtUnsafe(i).x != x || blocks.AtUnsafe(i).y != y) {
            if (free == SIZE_MAX && blocks.AtUnsafe(i).path.IsEmpty()) free = i;
            continue;
        }
        block = i;
    }
}
size_t GetProfileCount(MathLib::FileSystem& fs, const MathLib::Array<MathLib::String>& fileList, size_t currentFile) {
    MathLib::JSON json;
    return json.LoadFromPath(fs, fileList.AtUnsafe(currentFile) + ".json") ? json.GetChildrenCount() : 1;
}
void Main(int, char**, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager) {
    MathLib::Directory dir = MathLib::Directory(fs, "Data/MapGenerator"_M);
    const MathLib::String mapPath = "bin/Map.bin";
    const MathLib::String fontPath = "Data/Fonts/zap-light16.psf";
    MathLib::PSF1 font;
    if (!font.LoadFromPath(fs, fontPath)) MathLib::Panic("Failed to load font");
    const size_t uiHeight = 192;
    const size_t width = 320;
    const size_t height = 320 + uiHeight;
    const size_t cellSize = 32;
    const size_t drawCellX = ((width + cellSize - 1) / cellSize);
    const size_t drawCellY = ((height - uiHeight + cellSize - 1) / cellSize);
    const size_t centerX = width / 2;
    const size_t centerY = (height - uiHeight) / 2;
    MathLib::Renderer* renderer = windowManager.MakeRenderer("MapGenerator", width, height);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    MathLib::Dictionary<MathLib::String, MathLib::Aseprite> cachedTextures;
    const MathLib::Array<MathLib::String> fileList = GetFileList(dir);
    size_t currentFile = 0;
    // TODO: currentProfile
    size_t currentProfile = 0;
    ssize_t offsetX = 0;
    ssize_t offsetY = 0;
    DrawMode drawMode = DrawMode::All;
    bool selectForeground = true;
    MathLib::Array<Block> foreground;
    MathLib::Array<Block> background;
    MathLib::Array<Index> index;
    LoadMap(fs, mapPath, foreground, background, index);
    bool drawGrid = true;
    bool update = true;
    MathLib::num_t prevTime = MathLib::GetTime();
    while (true) {
        const MathLib::num_t time = MathLib::GetTime();
        std::cout << "FPS: " << 1 / (time - prevTime) << std::endl;
        prevTime = time;
        if (update) {
            update = false;
            renderer->Fill(0);
            DrawMap(*renderer, cellSize, offsetX * cellSize, offsetY * cellSize, foreground, background, drawMode, dir, cachedTextures);
            renderer->FillRectangle(centerX, height - uiHeight / 2, width, uiHeight, 0x000000ff);
            const size_t size = fileList.GetSize();
            size_t dy = 0;
            size_t x = 0;
            size_t y = height - uiHeight;
            size_t sx;
            size_t sy;
            for (size_t i = 0; i < size; i++) {
                if (i == currentFile) {
                    sx = x;
                    sy = y;
                }
                DrawTextureSelecion(i, currentFile, dy, x, y, *renderer, dir, fileList, cachedTextures);
            }
            if (size) DrawTextureSelecion(currentFile, currentFile, dy, sx, sy, *renderer, dir, fileList, cachedTextures);
            if (drawGrid) renderer->DrawGrid(centerX, centerY, cellSize, cellSize, drawCellX, drawCellY, UINT32_MAX);
            renderer->DrawLinePararellToOX(0, width, height - uiHeight, 0xffff00ff);
            ssize_t drawX = 0;
            ssize_t drawY = renderer->GetHeight() - font.GetHeight();
            renderer->PutsFromLeft("Position: ["_M, font, drawX, drawY, UINT32_MAX, 0);
            drawX += font.GetWidth() * 11;
            if (offsetX < 0) {
                renderer->PutsFromLeft('-'_M, font, drawX, drawY, UINT32_MAX, 0);
                drawX += font.GetWidth();
            }
            if (true) {
                const MathLib::String str = MathLib::ToString(MathLib::Abs(offsetX), 10);
                renderer->PutsFromLeft(str, font, drawX, drawY, UINT32_MAX, 0);
                drawX += font.GetWidth() * str.GetSize();
            }
            renderer->PutsFromLeft(", "_M, font, drawX, drawY, UINT32_MAX, 0);
            drawX += font.GetWidth() * 2;
            if (offsetY > 0) {
                renderer->PutsFromLeft('-'_M, font, drawX, drawY, UINT32_MAX, 0);
                drawX += font.GetWidth();
            }
            if (true) {
                const MathLib::String str = MathLib::ToString(MathLib::Abs(offsetY), 10);
                renderer->PutsFromLeft(str, font, drawX, drawY, UINT32_MAX, 0);
                drawX += font.GetWidth() * str.GetSize();
            }
            renderer->PutsFromLeft(']'_M, font, drawX, drawY, UINT32_MAX, 0);
            drawX = 0;
            drawY -= font.GetHeight();
            renderer->PutsFromLeft("Draw mode: "_M, font, drawX, drawY, UINT32_MAX, 0);
            drawX += font.GetWidth() * 11;
            switch (drawMode) {
                case DrawMode::All: {
                    renderer->PutsFromLeft("all"_M, font, drawX, drawY, UINT32_MAX, 0);
                    break;
                }
                case DrawMode::BackgroundOnly: {
                    renderer->PutsFromLeft("background only"_M, font, drawX, drawY, UINT32_MAX, 0);
                    break;
                }
                case DrawMode::ForegroundOnly: {
                    renderer->PutsFromLeft("foreground only"_M, font, drawX, drawY, UINT32_MAX, 0);
                    break;
                }
                default: {
                    renderer->PutsFromLeft("unknown"_M, font, drawX, drawY, UINT32_MAX, 0);
                    break;
                }
            }
            drawX = 0;
            drawY -= font.GetHeight();
            renderer->PutsFromLeft("Select mode: "_M + (selectForeground ? "foreground" : "background"), font, drawX, drawY, UINT32_MAX, 0);
            drawY -= font.GetHeight();
            renderer->PutsFromLeft("Current profile: "_M + MathLib::ToString(currentProfile, 10) + '/' + MathLib::ToString(GetProfileCount(dir, fileList, currentFile), 10), font, drawX, drawY, UINT32_MAX, 0);
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        if (event.type == MathLib::Event::Type::KeyPressed && event.pressed) switch (event.key) {
            case '0' ... '9': {
                const size_t selected = event.key - '0';
                const size_t max = GetProfileCount(dir, fileList, currentFile);
                if (max <= selected) break;
                currentProfile = selected;
                update = true;
                break;
            }
            case 'q': {
                if (fileList.IsEmpty()) break;
                if (!currentFile) currentFile = fileList.GetSize() - 1;
                else currentFile--;
                currentProfile = 0;
                update = true;
                break;
            }
            case 'e': {
                if (fileList.IsEmpty()) break;
                currentFile = (currentFile + 1) % fileList.GetSize();
                currentProfile = 0;
                update = true;
                break;
            }
            case 'c': {
                drawMode = (DrawMode)(((uint8_t)drawMode + 1) % (uint8_t)DrawMode::Count);
                update = true;
                break;
            }
            case 'v': {
                selectForeground = !selectForeground;
                update = true;
                break;
            }
            case 'g': {
                drawGrid = !drawGrid;
                update = true;
                break;
            }
            case 'w': {
                offsetY--;
                update = true;
                break;
            }
            case 's': {
                offsetY++;
                update = true;
                break;
            }
            case 'a': {
                offsetX--;
                update = true;
                break;
            }
            case 'd': {
                offsetX++;
                update = true;
                break;
            }
            default: break;
        }
        if (event.type == MathLib::Event::Type::MousePressed && event.pressed && !fileList.IsEmpty() && event.mouseY <= height - uiHeight) {
            const ssize_t x = event.mouseX / cellSize + offsetX;
            const ssize_t y = event.mouseY / cellSize + offsetY;
            size_t block = SIZE_MAX;
            size_t free = SIZE_MAX;
            FindBlock(x, y, selectForeground ? foreground : background, block, free);
            switch (event.mouseButton) {
                case MathLib::Event::MouseButton::Left: {
                    const Block tmp = Block(fileList.AtUnsafe(currentFile), currentProfile, x, y);
                    if (selectForeground) {
                        if (block != SIZE_MAX) OverwriteForegroundBlock(block, tmp, foreground, index);
                        else if (free != SIZE_MAX) OverwriteForegroundBlock(free, tmp, foreground, index);
                        else AddForegroundBlock(tmp, foreground, index);
                    }
                    else {
                        if (block != SIZE_MAX) OverwriteBackgroundBlock(block, tmp, background);
                        else if (free != SIZE_MAX) OverwriteBackgroundBlock(free, tmp, background);
                        else AddBackgroundBlock(tmp, background);
                    }
                    break;
                }
                case MathLib::Event::MouseButton::Right: {
                    if (block == SIZE_MAX) break;
                    if (selectForeground) RemoveForegroundBlock(block, foreground, index);
                    else RemoveBackgroundBlock(block, background);
                    break;
                }
                default: break;
            }
            update = true;
        }
    }
    SaveMap(fs, mapPath, foreground, background, index);
}