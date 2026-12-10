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

#include "Block.hpp"
#include <Grid.hpp>

Block::Block(void) : centerX(SIZE_MAX), centerY(SIZE_MAX), state(State::Dead) {}
Block::Block(ssize_t centerX, ssize_t centerY) : centerX(centerX), centerY(centerY), state(State::Normal) {}
bool Block::Equals(const Block& other) const {
    return centerX == other.centerX && centerY == other.centerY && state == other.state;
}
MathLib::Matrix<Block> ResetBlocks(ssize_t centerX, ssize_t centerY, size_t blockWidth, size_t blockHeight, size_t cellsX, size_t cellsY) {
    const MathLib::Matrix<MathLib::SingleTypePair<ssize_t>> grid = MathLib::GetGridCellsCenter(centerX, centerY, blockWidth, blockHeight, cellsX, cellsY);
    const size_t width = grid.GetWidth();
    const size_t height = grid.GetHeight();
    MathLib::Matrix<Block> ret = MathLib::Matrix<Block>(width, height);
    for (size_t y = 0; y < height; y++)
        for (size_t x = 0; x < width; x++) ret.AtUnsafe(x, y) = Block(grid.AtUnsafe(x, y).first, grid.AtUnsafe(x, y).second);
    ret.AtUnsafe(0, height - 1).state = Block::State::Final;    
    return ret;
}