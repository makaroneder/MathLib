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

#ifndef MathLib_3D_QuakeMDL_Header_H
#define MathLib_3D_QuakeMDL_Header_H
#include "QuakeMDLVector.hpp"
#include <stdint.h>

namespace MathLib {
    struct QuakeMDLHeader {
        static constexpr const char* expectedSignature = "IDPO";
        static constexpr uint32_t expectedVersion = 6;
        enum class SynchronizationType : uint32_t {
            Synchronized = 0,
            Random,
        };

        char signature[4];
        uint32_t version;
        QuakeMDLVector scale;
        QuakeMDLVector translate;
        float boundingRadius;
        QuakeMDLVector camera;
        uint32_t textures;
        uint32_t textureWidth;
        uint32_t textureHeight;
        uint32_t vertices;
        uint32_t triangles;
        uint32_t frames;
        SynchronizationType synchronizationType;
        uint32_t flags;
        float size;

        [[nodiscard]] bool IsValid(void) const;
    } __attribute__((packed));
}

#endif