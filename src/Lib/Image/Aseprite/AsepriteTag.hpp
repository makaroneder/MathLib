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

#ifndef MathLib_Image_Aseprite_Tag_H
#define MathLib_Image_Aseprite_Tag_H
#include "AsepriteString.hpp"

namespace MathLib {
    struct AsepriteTag {
        enum class Direction : uint8_t {
            Forward = 0,
            Reverse,
            PingPong,
            ReversePingPong,
        };
        uint16_t startFrame;
        uint16_t endFrame;
        Direction direction;
        uint16_t repeat;
        uint16_t reserved1[3];
        uint8_t rgb[3];
        uint8_t reserved2;
        AsepriteString name;
    } __attribute__((packed));
}

#endif