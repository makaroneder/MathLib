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

#ifndef KernelRenderer_H
#define KernelRenderer_H
#include <Renderer.hpp>

struct KernelRenderer : MathLib::Renderer {
    KernelRenderer(size_t width, size_t height);
    KernelRenderer(size_t width, size_t height, uint32_t* framebuffer, const MathLib::Color& fieldPosition);
    [[nodiscard]] virtual bool Update(void) override;
    [[nodiscard]] virtual MathLib::Event GetEvent(void) override;
    [[nodiscard]] bool AddEvent(const MathLib::Event& event);
    [[nodiscard]] uint32_t MapColor(uint32_t color) const;

    private:
    MathLib::Array<MathLib::Event> events;
    uint32_t* framebuffer;
    MathLib::Color fieldPosition;
};
extern KernelRenderer* renderer;

#endif