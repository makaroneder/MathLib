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

#include "Map.hpp"
#include <Interfaces/ComparisionFunction.hpp>

void SortMap(MathLib::Array<Block>& blocks) {
    if (!blocks.BubbleSort(MathLib::ComparisionFunction<Block>(MathLib::ComparisionFunctionType::GreaterThan))) MathLib::Panic("Failed to sort map");
}
void SortIndex(MathLib::Array<Index>& index) {
    if (!index.BubbleSort(MathLib::ComparisionFunction<Index>(MathLib::ComparisionFunctionType::GreaterThan))) MathLib::Panic("Failed to sort index");
}
void SaveMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& foreground, MathLib::Array<Block>& background, MathLib::Array<Index>& index) {
    MathLib::File file = fs.Open(outputPath, MathLib::OpenMode::Write);
    if (!file.Write<size_t>(index.GetSize())) MathLib::Panic("Failed to save index count");
    for (const Index& tmp : index)
        if (!tmp.Save(file)) MathLib::Panic("Failed to save index");
    if (!file.Write<size_t>(foreground.GetSize())) MathLib::Panic("Failed to save foreground block count");
    for (const Block& block : foreground)
        if (!block.Save(file)) MathLib::Panic("Failed to save foreground block");
    if (!file.Write<size_t>(background.GetSize())) MathLib::Panic("Failed to save background block count");
    for (const Block& block : background)
        if (!block.Save(file)) MathLib::Panic("Failed to save background block");
}
void LoadMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& foreground, MathLib::Array<Block>& background, MathLib::Array<Index>& index) {
    MathLib::File file = fs.Open(outputPath, MathLib::OpenMode::Read);
    if (!file.Exists()) return;
    size_t indexCount;
    if (!file.Read<size_t>(indexCount)) MathLib::Panic("Failed to load index count");
    index = indexCount;
    for (Index& tmp : index)
        if (!tmp.Load(file)) MathLib::Panic("Failed to load index");
    size_t fgBlockCount;
    if (!file.Read<size_t>(fgBlockCount)) MathLib::Panic("Failed to load foreground block count");
    foreground = fgBlockCount;
    for (Block& block : foreground)
        if (!block.Load(file)) MathLib::Panic("Failed to load foreground block");
    size_t bgBlockCount;
    if (!file.Read<size_t>(bgBlockCount)) MathLib::Panic("Failed to load background block count");
    background = bgBlockCount;
    for (Block& block : background)
        if (!block.Load(file)) MathLib::Panic("Failed to load background block");
}
void RemoveForegroundBlockInternal(size_t i, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    if (blocks.AtUnsafe(i).path.IsEmpty()) return;
    const MathLib::ComparisionFunction<Index> compare = MathLib::ComparisionFunction<Index>(MathLib::ComparisionFunctionType::GreaterThan);
    const size_t tmp = index.BinarySearch(compare, Index(blocks.AtUnsafe(i).path));
    if (tmp == SIZE_MAX) MathLib::Panic("Block not registered in index");
    const ssize_t size = index.AtUnsafe(tmp).positions.GetSize();
    MathLib::Array<MathLib::SingleTypePair<ssize_t>> positions = size - 1;
    bool skip = false;
    for (ssize_t j = 0; j < size - 1; j++) {
        if (index.AtUnsafe(tmp).positions.AtUnsafe(j + skip) == MathLib::SingleTypePair<ssize_t>(blocks.AtUnsafe(i).x, blocks.AtUnsafe(i).y)) {
            skip = true;
            j--;
            continue;
        }
        positions.AtUnsafe(j) = index.AtUnsafe(tmp).positions.AtUnsafe(j + skip);
    }
    index.AtUnsafe(tmp).positions = positions;
    blocks.AtUnsafe(i) = Block();
}
void RemoveForegroundBlock(size_t i, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    RemoveForegroundBlockInternal(i, blocks, index);
    SortMap(blocks);
}
void AddBlockToIndex(const Block& block, MathLib::Array<Index>& index) {
    const MathLib::ComparisionFunction<Index> compare = MathLib::ComparisionFunction<Index>(MathLib::ComparisionFunctionType::GreaterThan);
    const size_t tmp = index.BinarySearch(compare, Index(block.path));
    if (tmp == SIZE_MAX) {
        if (!index.Add(Index(block.path, MathLib::SingleTypePair<ssize_t>(block.x, block.y)))) MathLib::Panic("Failed to add block to index");
        SortIndex(index);
        return;
    }
    if (!index.AtUnsafe(tmp).positions.Add(MathLib::SingleTypePair<ssize_t>(block.x, block.y))) MathLib::Panic("Failed to add block position to index");
    if (!index.AtUnsafe(tmp).positions.CocktailShakerSort(MathLib::MakeFunctionT<bool, MathLib::SingleTypePair<ssize_t>, MathLib::SingleTypePair<ssize_t>>([](MathLib::SingleTypePair<ssize_t> a, MathLib::SingleTypePair<ssize_t> b) -> bool {
        return Block(a) > Block(b);
    }))) MathLib::Panic("Failed to sort index entry");
}
void AddForegroundBlock(const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    AddBlockToIndex(block, index);
    if (!blocks.Add(block)) MathLib::Panic("Failed to add foreground block");
    SortMap(blocks);
}
void OverwriteForegroundBlock(size_t i, const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    if (blocks.AtUnsafe(i).path.GetSize()) RemoveForegroundBlockInternal(i, blocks, index);
    AddBlockToIndex(block, index);
    blocks.AtUnsafe(i) = block;
    SortMap(blocks);
}
void RemoveBackgroundBlock(size_t i, MathLib::Array<Block>& blocks) {
    blocks.AtUnsafe(i) = Block();
    SortMap(blocks);
}
void AddBackgroundBlock(const Block& block, MathLib::Array<Block>& blocks) {
    if (!blocks.Add(block)) MathLib::Panic("Failed to add background block");
    SortMap(blocks);
}
void OverwriteBackgroundBlock(size_t i, const Block& block, MathLib::Array<Block>& blocks) {
    blocks.AtUnsafe(i) = block;
    SortMap(blocks);
}
void DrawMap(MathLib::Renderer& renderer, ssize_t cellSize, ssize_t offsetX, ssize_t offsetY, const MathLib::Array<Block>& foreground, const MathLib::Array<Block>& background, DrawMode mode, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures) {
    const MathLib::ComparisionFunction<Block> compare = MathLib::ComparisionFunction<Block>(MathLib::ComparisionFunctionType::GreaterThan);
    const MathLib::Array<Block>* const blocks[] = {
        (mode == DrawMode::All || mode == DrawMode::ForegroundOnly) ? &foreground : nullptr,
        (mode == DrawMode::All || mode == DrawMode::BackgroundOnly) ? &background : nullptr,
    };
    const ssize_t minBlocksX = offsetX / cellSize;
    const ssize_t minBlocksY = offsetY / cellSize;
    const ssize_t maxBlocksX = (renderer.GetWidth() + offsetX + cellSize - 1) / cellSize;
    const ssize_t maxBlocksY = (renderer.GetHeight() + offsetY + cellSize - 1) / cellSize;
    for (ssize_t y = minBlocksY; y < maxBlocksY; y++) {
        for (ssize_t x = minBlocksX; x < maxBlocksX; x++) {
            for (uint8_t i = 0; i < 2; i++) {
                if (!blocks[i]) continue;
                const size_t j = blocks[i]->BinarySearch(compare, Block(x, y));
                if (j == SIZE_MAX || blocks[i]->AtUnsafe(j).path.IsEmpty()) continue;
                const MathLib::Image texture = LoadTexture(blocks[i]->AtUnsafe(j).path, fs, cachedTextures).AtUnsafe(0);
                renderer.DrawImage(texture, x * cellSize - offsetX + texture.GetWidth() / 2, y * cellSize + cellSize - offsetY - texture.GetHeight() / 2);
            }
        }
    }
}
MathLib::Aseprite LoadTexture(const MathLib::String& texture, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures) {
    MathLib::Aseprite ret;
    const MathLib::Expected<MathLib::Aseprite> tmp = cachedTextures.Get(texture);
    if (tmp.HasValue()) ret = tmp.Get();
    else {
        if (!ret.LoadFromPath(fs, texture)) MathLib::Panic("Failed to load texture "_M + texture);
        if (!cachedTextures.Add(texture, ret)) MathLib::Panic("Failed to cache texture "_M + texture);
    }
    if (ret.IsEmpty()) MathLib::Panic("Texture "_M + texture + " is empty");
    return ret;
}