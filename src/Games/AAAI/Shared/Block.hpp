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

#ifndef Block_H
#define Block_H
#include <Interfaces/Saveable.hpp>
#include <SingleTypePair.hpp>

struct Block;
struct Block : MathLib::Orderable<Block>, MathLib::Saveable {
    MathLib::String path;
    size_t profile;
    ssize_t x;
    ssize_t y;

    Block(void);
    Block(ssize_t x, ssize_t y);
    Block(const MathLib::SingleTypePair<ssize_t>& position);
    Block(const MathLib::String& path, size_t profile, ssize_t x, ssize_t y);
    [[nodiscard]] virtual bool LessThanEqual(const Block& other) const override;
    [[nodiscard]] virtual bool Save(MathLib::Writable& file) const override;
    [[nodiscard]] virtual bool Load(MathLib::Readable& file) override;
};

#endif