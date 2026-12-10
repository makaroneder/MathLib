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

#ifndef Action_H
#define Action_H
#include <Interfaces/Orderable.hpp>
#include <Interfaces/Printable.hpp>

struct Action;
struct Action : MathLib::Orderable<Action>, MathLib::Printable {
    enum class Type : uint8_t {
        Ignore,
        Scrape,
        Save,
        IgnoreException,
    };
    MathLib::String prefix;
    Type type;

    Action(void);
    Action(Type type, const MathLib::Sequence<char>& prefix);
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
    [[nodiscard]] virtual bool LessThanEqual(const Action& other) const override;
};

#endif