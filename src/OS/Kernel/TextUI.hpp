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

#ifndef TextUI_H
#define TextUI_H
#include <Interfaces/ByteDevice.hpp>
#include <SingleTypePair.hpp>

struct TextUI : MathLib::Writable {
    TextUI(uint32_t bgColor, uint32_t fgColor);
    [[nodiscard]] size_t GetSize(void) const;
    [[nodiscard]] virtual size_t GetWidth(void) const = 0;
    [[nodiscard]] virtual size_t GetHeight(void) const = 0;
    virtual void SetPosition(const MathLib::SingleTypePair<size_t>& pos) = 0;
    [[nodiscard]] virtual MathLib::SingleTypePair<size_t> GetPosition(void) const = 0;
    [[nodiscard]] bool Clear(void);

    uint32_t bgColor;
    uint32_t fgColor;
};
extern TextUI* textUI;

#endif