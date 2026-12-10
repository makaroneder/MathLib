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

#ifndef Bullet_H
#define Bullet_H
#include <Image/Animation.hpp>

struct Bullet;
struct Bullet : MathLib::Comparable<Bullet> {
    static constexpr float speed = 100;
    enum class Type : uint8_t {
        None,
        Up,
        Down,
        Left,
        Right,
    };
    MathLib::Animation animation;
    float x;
    float y;
    Type type;

    Bullet(void);
    Bullet(const MathLib::Video* video, float x, float y, Type type);
    [[nodiscard]] bool IsValid(void) const;
    [[nodiscard]] bool Draw(MathLib::Renderer& renderer, float offsetX, float offsetY, float deltaTime);
    [[nodiscard]] virtual bool Equals(const Bullet& other) const override;
};

#endif