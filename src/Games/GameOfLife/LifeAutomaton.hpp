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

#ifndef LifeAutomaton_H
#define LifeAutomaton_H
#include "Pattern.hpp"
#include <Renderer.hpp>

struct LifeAutomaton : MathLib::Printable {
    static constexpr const char* replicator = "B1357/S1357";
    static constexpr const char* seeds = "B2/S";
    static constexpr const char* bouncingBackGlider = "B25/S4";
    static constexpr const char* lifeWithoutDeath = "B3/S012345678";
    static constexpr const char* life = "B3/S23";
    static constexpr const char* life34 = "B34/S34";
    static constexpr const char* diamoeba = "B35678/S5678";
    static constexpr const char* rule2x2 = "B36/S125";
    static constexpr const char* highLife = "B36/S23";
    static constexpr const char* dayAndNight = "B3678/S34678";
    static constexpr const char* morley = "B368/S245";
    static constexpr const char* anneal = "B4678/S35678";

    LifeAutomaton(size_t width, size_t height, const MathLib::Sequence<char>& rule);
    [[nodiscard]] size_t GetWidth(void) const;
    [[nodiscard]] size_t GetHeight(void) const;
    void Set(size_t x, size_t y, bool value);
    void Set(const Pattern& pattern);
    [[nodiscard]] uint8_t GetNeighbours(size_t x, size_t y) const;
    [[nodiscard]] LifeAutomaton Update(void) const;
    [[nodiscard]] MathLib::Image ToImage(uint32_t deadColor, uint32_t aliveColor) const;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;

    private:
    MathLib::Matrix<uint8_t> data;
    MathLib::Array<uint8_t> birth;
    MathLib::Array<uint8_t> survival;
};

#endif