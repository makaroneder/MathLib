#ifndef Map_H
#define Map_H
#include "Block.hpp"
#include "Index.hpp"
#include <Renderer.hpp>
#include <Interfaces/Dictionary.hpp>
#include <Image/Aseprite/Aseprite.hpp>

void SortMap(MathLib::Array<Block>& blocks);
void SortIndex(MathLib::Array<Index>& index);
void RemoveBlock(size_t i, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void AddBlock(const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void OverwriteBlock(size_t i, const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void SaveMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void LoadMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void DrawMap(MathLib::Renderer& renderer, ssize_t cellSize, ssize_t offsetX, ssize_t offsetY, const MathLib::Array<Block>& blocks, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures);
[[nodiscard]] MathLib::Aseprite LoadTexture(const MathLib::String& texture, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures);

#endif