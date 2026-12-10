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

#ifndef DebugTextUI_H
#define DebugTextUI_H
#include "TextUI.hpp"

struct DebugTextUI : TextUI {
    DebugTextUI(void);
    [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) override;
    [[nodiscard]] virtual size_t GetWidth(void) const override;
    [[nodiscard]] virtual size_t GetHeight(void) const override;
    virtual void SetPosition(const MathLib::SingleTypePair<size_t>& pos) override;
    [[nodiscard]] virtual MathLib::SingleTypePair<size_t> GetPosition(void) const override;
};

#endif