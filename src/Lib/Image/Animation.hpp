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

#ifndef MathLib_Image_Animation_H
#define MathLib_Image_Animation_H
#include "Video.hpp"
#include "../Renderer.hpp"

namespace MathLib {
    struct Animation;
    struct Animation : Comparable<Animation> {
        Animation(void);
        Animation(const Video* video);
        [[nodiscard]] bool IsEmpty(void) const;
        [[nodiscard]] size_t GetWidth(void) const;
        [[nodiscard]] size_t GetHeight(void) const;
        void Draw(Renderer& renderer, ssize_t centerX, ssize_t centerY) const;
        [[nodiscard]] bool CopyTo(Renderer& renderer) const;
        void Reset(void);
        bool Update(const num_t& value);
        void Reverse(const num_t& value);
        [[nodiscard]] virtual bool Equals(const Animation& other) const override;

        private:
        const Video* video;
        num_t timeLeft;
        size_t frame;
    };
}

#endif