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

#ifndef Card_H
#define Card_H
#include <Geometry/Cuboid.hpp>

struct Card;
struct Card : MathLib::Orderable<Card>, MathLib::Printable {
    static constexpr MathLib::num_t width = 0.64;
    static constexpr MathLib::num_t height = 0.96;
    static constexpr MathLib::num_t padding = 0.1;
    enum class Type : uint8_t {
        C2 = 0,
        C3,
        C4,
        C5,
        C6,
        C7,
        C8,
        C9,
        C10,
        Jack,
        Queen,
        King,
        Ace,
        TypeCount,
    };
    enum class Color : uint8_t {
        Clubs = 0,
        Diamonds,
        Hearts,
        Spades,
        ColorCount,
    };
    Type type;
    Color color;
    bool selected;

    Card(Type type = Type::TypeCount, Color color = Color::ColorCount);
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    template <typename T>
    [[nodiscard]] static MathLib::Cuboid<T> ToCuboid(const MathLib::Matrix<T>& position) {
        return MathLib::Cuboid<T>(position, MathLib::CreateVector<T>(width, height, 0.01));
    }
    [[nodiscard]] virtual bool LessThanEqual(const Card& other) const override;
};

#endif