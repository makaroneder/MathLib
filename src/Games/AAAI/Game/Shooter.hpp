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

#ifndef Shooter_H
#define Shooter_H
#include <Image/Animation.hpp>

struct Shooter;
struct Shooter : MathLib::Comparable<Shooter> {
    MathLib::Animation animation;
    MathLib::Animation attackAnimation;
    float x;
    float y;
    bool alive;

    Shooter(void);
    Shooter(const MathLib::Video* animation, const MathLib::Video* attackAnimation, float x, float y);
    [[nodiscard]] virtual bool Equals(const Shooter& other) const override;
    void Draw(MathLib::Renderer& renderer, ssize_t cellSize, float offsetX, float offsetY) const;
};

#endif