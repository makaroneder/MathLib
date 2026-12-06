#include "../Shared/Map.hpp"
#include <Image/Aseprite/Aseprite.hpp>
#include <Interfaces/Dictionary.hpp>
#include <FileSystem/Directory.hpp>
#include <WindowManager.hpp>
#include <Defer.hpp>
#include <Grid.hpp>
#include <iostream>

MathLib::Array<MathLib::String> GetFileList(MathLib::FileSystem& fs) {
    const MathLib::Array<MathLib::FileInfo> fileInfos = fs.ReadDirectory(""_M);
    MathLib::Array<MathLib::String> fileList;
    for (const MathLib::FileInfo& fileInfo : fileInfos)
        if (fileInfo.type == MathLib::FileInfo::Type::File && !fileList.Add(fileInfo.path)) MathLib::Panic("Failed to read directory");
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
void Main(int, char**, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager) {
    MathLib::Directory dir = MathLib::Directory(fs, "Data/MapGenerator"_M);
    const MathLib::String outputPath = "bin/Map.bin";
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
    MathLib::Array<MathLib::String> fileList = GetFileList(dir);
    size_t currentFile = 0;
    ssize_t offsetX = 0;
    ssize_t offsetY = 0;
    MathLib::Array<Block> blocks;
    MathLib::Array<Index> index;
    LoadMap(fs, outputPath, blocks, index);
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
            DrawMap(*renderer, cellSize, offsetX * cellSize, offsetY * cellSize, blocks, dir, cachedTextures);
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
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        if (event.type == MathLib::Event::Type::KeyPressed && event.pressed) switch (event.key) {
            case 'f': {
                SaveMap(fs, outputPath, blocks, index);
                break;
            }
            case 'v': {
                LoadMap(fs, outputPath, blocks, index);
                update = true;
                break;
            }
            case 'x': {
                blocks = MathLib::Array<Block>();
                update = true;
                break;
            }
            case 'r': {
                cachedTextures = MathLib::Dictionary<MathLib::String, MathLib::Aseprite>();
                fileList = GetFileList(dir);
                update = true;
                break;
            }
            case 'e': {
                if (!fileList.IsEmpty()) currentFile = (currentFile + 1) % fileList.GetSize();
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
            for (size_t i = 0; i < blocks.GetSize(); i++) {
                if (blocks.AtUnsafe(i).x != x || blocks.AtUnsafe(i).y != y) {
                    if (free == SIZE_MAX && blocks.AtUnsafe(i).path.IsEmpty()) free = i;
                    continue;
                }
                block = i;
            }
            switch (event.mouseButton) {
                case MathLib::Event::MouseButton::Left: {
                    const Block tmp = Block(fileList.AtUnsafe(currentFile), x, y);
                    if (block != SIZE_MAX) OverwriteBlock(block, tmp, blocks, index);
                    else if (free != SIZE_MAX) OverwriteBlock(free, tmp, blocks, index);
                    else AddBlock(tmp, blocks, index);
                    break;
                }
                case MathLib::Event::MouseButton::Right: {
                    if (block == SIZE_MAX) break;
                    RemoveBlock(block, blocks, index);
                    SortMap(blocks);
                    break;
                }
                default: break;
            }
            update = true;
        }
    }
    SaveMap(fs, outputPath, blocks, index);
}