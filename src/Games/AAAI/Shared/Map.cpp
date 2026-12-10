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
    if (!blocks.CocktailShakerSort(MathLib::ComparisionFunction<Block>(MathLib::ComparisionFunctionType::GreaterThan))) MathLib::Panic("Failed to sort map");
}
void SortIndex(MathLib::Array<Index>& index) {
    if (!index.CocktailShakerSort(MathLib::ComparisionFunction<Index>(MathLib::ComparisionFunctionType::GreaterThan))) MathLib::Panic("Failed to sort index");
}
void SaveMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    MathLib::File file = fs.Open(outputPath, MathLib::OpenMode::Write);
    if (!file.Write<size_t>(index.GetSize())) MathLib::Panic("Failed to save index count");
    for (const Index& tmp : index)
        if (!tmp.Save(file)) MathLib::Panic("Failed to save index");
    if (!file.Write<size_t>(blocks.GetSize())) MathLib::Panic("Failed to save block count");
    for (const Block& block : blocks)
        if (!block.Save(file)) MathLib::Panic("Failed to save block");
}
void LoadMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    MathLib::File file = fs.Open(outputPath, MathLib::OpenMode::Read);
    if (!file.Exists()) return;
    size_t indexCount;
    if (!file.Read<size_t>(indexCount)) MathLib::Panic("Failed to load index count");
    index = indexCount;
    for (Index& tmp : index)
        if (!tmp.Load(file)) MathLib::Panic("Failed to load index");
    size_t blockCount;
    if (!file.Read<size_t>(blockCount)) MathLib::Panic("Failed to load block count");
    blocks = blockCount;
    for (Block& block : blocks)
        if (!block.Load(file)) MathLib::Panic("Failed to load block");
}
void RemoveBlock(size_t i, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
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
void AddBlock(const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    AddBlockToIndex(block, index);
    if (!blocks.Add(block)) MathLib::Panic("Failed to add block");
    SortMap(blocks);
}
void OverwriteBlock(size_t i, const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index) {
    if (blocks.AtUnsafe(i).path.GetSize()) RemoveBlock(i, blocks, index);
    AddBlockToIndex(block, index);
    blocks.AtUnsafe(i) = block;
    SortMap(blocks);
}
void DrawMap(MathLib::Renderer& renderer, ssize_t cellSize, ssize_t offsetX, ssize_t offsetY, const MathLib::Array<Block>& blocks, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures) {
    const MathLib::ComparisionFunction<Block> compare = MathLib::ComparisionFunction<Block>(MathLib::ComparisionFunctionType::GreaterThan);
    const ssize_t minBlocksX = offsetX / cellSize;
    const ssize_t minBlocksY = offsetY / cellSize;
    const ssize_t maxBlocksX = (renderer.GetWidth() + offsetX + cellSize - 1) / cellSize;
    const ssize_t maxBlocksY = (renderer.GetHeight() + offsetY + cellSize - 1) / cellSize;
    for (ssize_t y = minBlocksY; y < maxBlocksY; y++) {
        for (ssize_t x = minBlocksX; x < maxBlocksX; x++) {
            const size_t i = blocks.BinarySearch(compare, Block(x, y));
            if (i == SIZE_MAX || blocks.AtUnsafe(i).path.IsEmpty()) continue;
            const MathLib::Image texture = LoadTexture(blocks.AtUnsafe(i).path, fs, cachedTextures).AtUnsafe(0);
            renderer.DrawImage(texture, x * cellSize - offsetX + texture.GetWidth() / 2, y * cellSize + cellSize - offsetY - texture.GetHeight() / 2);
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