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

#include "DebugTextUI.hpp"
#include <Logger.hpp>

DebugTextUI::DebugTextUI(void) : TextUI(0, 0) {}
size_t DebugTextUI::WriteSizedBuffer(const void* buffer, size_t size) {
    return MathLib::logger->WriteSizedBuffer(buffer, size);
}
size_t DebugTextUI::GetWidth(void) const {
    return 0;
}
size_t DebugTextUI::GetHeight(void) const {
    return 0;
}
void DebugTextUI::SetPosition(const MathLib::SingleTypePair<size_t>&) {}
MathLib::SingleTypePair<size_t> DebugTextUI::GetPosition(void) const {
    return MathLib::SingleTypePair<size_t>(0, 0);
}