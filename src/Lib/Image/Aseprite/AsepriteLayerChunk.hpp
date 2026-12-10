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

#ifndef MathLib_Image_Aseprite_LayerChunk_H
#define MathLib_Image_Aseprite_LayerChunk_H
#include "AsepriteChunkHeader.hpp"
#include "AsepriteString.hpp"

namespace MathLib {
    struct AsepriteLayerChunk : AsepriteChunkHeader {
        enum class Flag : uint8_t {
            Visible = 0,
            Editable,
            LockMovement,
            Background,
            PreferLinkedCels,
            DisplayCollapsed,
            ReferenceLayer,
        };
        enum class Type : uint16_t {
            Normal = 0,
            Group,
            Tilemap,
        };
        enum class BlendMode : uint16_t {
            Normal = 0,
            Multiply,
            Screen,
            Overlay,
            Darken,
            Lighten,
            ColorDodge,
            ColorBurn,
            HardLight,
            SoftLight,
            Difference,
            Exclusion,
            Hue,
            Saturation,
            Color,
            Luminosity,
            Addition,
            Subtract,
            Divide,
        };
        uint16_t flags;
        Type type;
        uint16_t childLevel;
        uint16_t defaultWidth;
        uint16_t defaultHeight;
        BlendMode blendMode;
        uint8_t opacity;
        uint8_t reserved2[3];
        AsepriteString name;

        AsepriteLayerChunk(uint16_t width, uint16_t height);
    } __attribute__((packed));
}

#endif