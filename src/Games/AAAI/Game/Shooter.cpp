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

#include "Shooter.hpp"

Shooter::Shooter(void) : animation(), attackAnimation(), x(), y(), alive(false) {}
Shooter::Shooter(const MathLib::Video* animation, const MathLib::Video* attackAnimation, float x, float y) : animation(animation), attackAnimation(attackAnimation), x(x), y(y), alive(true) {}
bool Shooter::Equals(const Shooter& other) const {
    return x == other.x && y == other.y;
}
void Shooter::Draw(MathLib::Renderer& renderer, ssize_t cellSize, float offsetX, float offsetY) const {
    const ssize_t dx = x - offsetX + animation.GetWidth() / 2;
    const ssize_t dy = y - offsetY + cellSize - animation.GetHeight() / 2;
    animation.Draw(renderer, dx, dy);
    attackAnimation.Draw(renderer, dx, dy);
}