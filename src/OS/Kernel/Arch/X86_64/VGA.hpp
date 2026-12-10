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

#ifdef __x86_64__
#ifndef VGA_H
#define VGA_H
#include "../../TextUI.hpp"

struct VGA : TextUI {
    enum class Color : uint8_t {
        Black = 0,
        Blue,
        Green,
        Cyan,
        Red,
        Purple,
        Brown,
        Gray,
        DarkGray,
        LightBlue,
        LightGreen,
        LightCyan,
        LightRed,
        LightPurple,
        Yellow,
        White,
        ColorCount,
    };
    static constexpr uint32_t colors[] = {
        0x000000ff,
        0x0000aaff,
        0x00aa00ff,
        0x00aaaaff,
        0xaa0000ff,
        0xaa00aaff,
        0xaa5500ff,
        0xaaaaaaff,
        0x555555ff,
        0x5555ffff,
        0x55ff55ff,
        0x55ffffff,
        0xff5555ff,
        0xff55ffff,
        0xffff55ff,
        0xffffffff,
    };
    VGA(uint32_t bgColor, uint32_t fgColor, uint8_t* buffer, size_t width, size_t height);
    [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) override;
    [[nodiscard]] virtual size_t GetWidth(void) const override;
    [[nodiscard]] virtual size_t GetHeight(void) const override;
    virtual void SetPosition(const MathLib::SingleTypePair<size_t>& pos) override;
    [[nodiscard]] virtual MathLib::SingleTypePair<size_t> GetPosition(void) const override;
    [[nodiscard]] Color ToVGAColor(uint32_t color) const;

    private:
    void Backspace(void);

    static constexpr size_t tabSize = 4;
    MathLib::SingleTypePair<size_t> position;
    uint8_t* buffer;
    size_t width;
    size_t height;
};

#endif
#endif