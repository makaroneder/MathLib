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

#include "Pattern.hpp"

Pattern::Pattern(const MathLib::Matrix<uint8_t>& data, const MathLib::Matrix<ssize_t>& position) : data(data), position(position) {}
MathLib::Matrix<ssize_t> Pattern::GetPosition(void) const {
    return position;
}
size_t Pattern::GetWidth(void) const {
    return data.GetWidth();
}
size_t Pattern::GetHeight(void) const {
    return data.GetHeight();
}
uint8_t Pattern::At(size_t x, size_t y) const {
    return data.At(x, y);
}
uint8_t& Pattern::At(size_t x, size_t y) {
    return data.At(x, y);
}