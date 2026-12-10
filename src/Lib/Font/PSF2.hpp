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

#ifndef MathLib_Font_PSF2_H
#define MathLib_Font_PSF2_H
#include "../Interfaces/Saveable.hpp"
#include "Font.hpp"

namespace MathLib {
    struct PSF2 : Font, Saveable {
        [[nodiscard]] virtual size_t GetWidth(void) const override;
        [[nodiscard]] virtual size_t GetHeight(void) const override;
        [[nodiscard]] virtual const uint8_t* GetGlyph(size_t glyph) const override;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;

        private:
        Array<uint8_t> glyphs;
        size_t width;
        size_t height;
        size_t bytesPerGlyph;
    };
}

#endif