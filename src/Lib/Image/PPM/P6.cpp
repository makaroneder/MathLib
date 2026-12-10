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

#include "P6.hpp"
#include "../../Color.hpp"

namespace MathLib {
    P6::P6(void) : SaveableImage() {}
    P6::P6(size_t width, size_t height) : SaveableImage(width, height) {}
    bool P6::Save(Writable& file) const {
        const size_t width = pixels.GetWidth();
        const size_t height = pixels.GetHeight();
        if (!file.Puts("P6\n") || !file.Puts(ToString(width)) || !file.Write<char>(' ') || !file.Puts(ToString(height)) || !file.Puts(" 255\n")) return false;
        for (size_t y = 0; y < height; y++) {
            for (size_t x = 0; x < width; x++) {
                const Color pixel = pixels.AtUnsafe(x, y);
                const uint8_t tmp[] = {
                    pixel.rgba.r,
                    pixel.rgba.g,
                    pixel.rgba.b,
                };
                if (!file.WriteBuffer(tmp, SizeOfArray(tmp) * sizeof(uint8_t))) return false;
            }
        }
        return true;
    }
    bool P6::Load(Readable& file) {
        char tmp[5] = { '\0', };
        if (!file.ReadBuffer(tmp, 3 * sizeof(char)) || String(tmp) != "P6\n") return false;
        const size_t width = StringToNumber(file.ReadUntil(' '));
        const Expected<char> tmp2 = file.Getc();
        if (!tmp2.HasValue() || tmp2.Get() != ' ') return false;
        const size_t height = StringToNumber(file.ReadUntil(' '));
        if (!file.ReadBuffer(tmp, 4 * sizeof(char)) || String(tmp) != " 255") return false;
        pixels = Matrix<uint32_t>(width, height);
        for (size_t y = 0; y < height; y++) {
            for (size_t x = 0; x < width; x++) {
                uint8_t tmp[3] = { 0, 0, 0, };
                if (!file.ReadBuffer(tmp, SizeOfArray(tmp) * sizeof(uint8_t))) return false;
                pixels.AtUnsafe(x, y) = Color(tmp[0], tmp[1], tmp[2], UINT8_MAX).hex;
            }
        }
        return true;
    }
}