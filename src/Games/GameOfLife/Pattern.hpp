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

#ifndef Pattern_H
#define Pattern_H
#include <Math/Matrix.hpp>

struct Pattern {
    Pattern(const MathLib::Matrix<uint8_t>& data, const MathLib::Matrix<ssize_t>& position);
    [[nodiscard]] MathLib::Matrix<ssize_t> GetPosition(void) const;
    [[nodiscard]] size_t GetWidth(void) const;
    [[nodiscard]] size_t GetHeight(void) const;
    [[nodiscard]] uint8_t At(size_t x, size_t y) const;
    [[nodiscard]] uint8_t& At(size_t x, size_t y);

    private:
    MathLib::Matrix<uint8_t> data;
    MathLib::Matrix<ssize_t> position;
};

#endif