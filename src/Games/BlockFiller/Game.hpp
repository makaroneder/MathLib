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

#ifndef Game_H
#define Game_H
#include "Block.hpp"
#include <Math/Matrix.hpp>
#include <CSV.hpp>

struct Game {
    MathLib::Matrix<Block> blocks;
    MathLib::Array<size_t> keys;
    size_t playerX;
    size_t playerY;

    Game(void);
    Game(const MathLib::CSV& csv, size_t screenWidth, size_t screenHeight, size_t blockWidth, size_t blockHeight);
    void Move(int8_t& dx, int8_t& dy);
};

#endif