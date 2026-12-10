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

#ifndef Block_H
#define Block_H
#include <Math/Matrix.hpp>

struct Block;
struct Block : MathLib::Comparable<Block> {
    enum class State : uint8_t {
        Normal,
        Dead,
        Final,
    };
    ssize_t centerX;
    ssize_t centerY;
    State state;

    Block(void);
    Block(ssize_t centerX, ssize_t centerY);
    [[nodiscard]] virtual bool Equals(const Block& other) const override;
};
MathLib::Matrix<Block> ResetBlocks(ssize_t centerX, ssize_t centerY, size_t blockWidth, size_t blockHeight, size_t cellsX, size_t cellsY);

#endif