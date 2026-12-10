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

#ifndef MathLib_3D_QuakeMDL_H
#define MathLib_3D_QuakeMDL_H
#include "../Model.hpp"
#include "QuakeMDLFrame.hpp"
#include "QuakeMDLHeader.hpp"
#include "QuakeMDLTriangle.hpp"
#include "QuakeMDLSkinType.hpp"
#include "QuakeMDLFrameType.hpp"
#include "../../Image/Image.hpp"
#include "QuakeMDLFrameGroup.hpp"
#include "QuakeMDLTextureCoordinate.hpp"
#include "../../Interfaces/Saveable.hpp"

namespace MathLib {
    struct QuakeMDL : Saveable {
        Array<Model> frames;

        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
    };
    extern Array<uint8_t> quakeMDLPalette;
}

#endif