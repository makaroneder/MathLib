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

#ifndef Map_H
#define Map_H
#include "Block.hpp"
#include "Index.hpp"
#include <Renderer.hpp>
#include <Interfaces/Dictionary.hpp>
#include <Image/Aseprite/Aseprite.hpp>

enum class DrawMode : uint8_t {
    All,
    BackgroundOnly,
    ForegroundOnly,
    Count,
};
void RemoveForegroundBlock(size_t i, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void AddForegroundBlock(const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void OverwriteForegroundBlock(size_t i, const Block& block, MathLib::Array<Block>& blocks, MathLib::Array<Index>& index);
void RemoveBackgroundBlock(size_t i, MathLib::Array<Block>& blocks);
void AddBackgroundBlock(const Block& block, MathLib::Array<Block>& blocks);
void OverwriteBackgroundBlock(size_t i, const Block& block, MathLib::Array<Block>& blocks);
void SaveMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& foreground, MathLib::Array<Block>& background, MathLib::Array<Index>& index);
void LoadMap(MathLib::FileSystem& fs, const MathLib::String& outputPath, MathLib::Array<Block>& foreground, MathLib::Array<Block>& background, MathLib::Array<Index>& index);
void DrawMap(MathLib::Renderer& renderer, ssize_t cellSize, ssize_t offsetX, ssize_t offsetY, const MathLib::Array<Block>& foreground, const MathLib::Array<Block>& background, DrawMode mode, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures);
[[nodiscard]] MathLib::Aseprite LoadTexture(const MathLib::String& texture, MathLib::FileSystem& fs, MathLib::Dictionary<MathLib::String, MathLib::Aseprite>& cachedTextures);

#endif