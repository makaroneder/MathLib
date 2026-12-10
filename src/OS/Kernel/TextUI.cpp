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

#include "TextUI.hpp"
#include <Math/Vector.hpp>

TextUI* textUI = nullptr;
TextUI::TextUI(uint32_t bgColor, uint32_t fgColor) : bgColor(bgColor), fgColor(fgColor) {}
size_t TextUI::GetSize(void) const {
    return GetWidth() * GetHeight();
}
bool TextUI::Clear(void) {
    const size_t size = GetSize();
    if (!size) return true;
    char buff[size];
    for (size_t i = 0; i < size; i++) buff[i] = ' ';
    SetPosition(MathLib::SingleTypePair<size_t>(0, 0));
    if (!WriteBuffer(buff, size)) return false;
    SetPosition(MathLib::SingleTypePair<size_t>(0, 0));
    return true;
}