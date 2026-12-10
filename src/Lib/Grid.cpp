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

#include "Grid.hpp"

namespace MathLib {
    Matrix<SingleTypePair<ssize_t>> GetGridCellsCenter(ssize_t centerX, ssize_t centerY, size_t width, size_t height, size_t cellsX, size_t cellsY) {
        Matrix<SingleTypePair<ssize_t>> ret = Matrix<SingleTypePair<ssize_t>>(cellsX, cellsY);
        const ssize_t leftX = centerX - width * cellsX / 2;
        const ssize_t topY = centerY - height * cellsY / 2;
        for (size_t y = 0; y < cellsY; y++) {
            const ssize_t tmp = topY + y * height + height / 2;
            for (size_t x = 0; x < cellsX; x++) ret.AtUnsafe(x, y) = SingleTypePair<ssize_t>(leftX + x * width + width / 2, tmp);
        }
        return ret;
    }
}