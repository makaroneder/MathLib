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

#ifndef MathLib_Event_H
#define MathLib_Event_H
#include "Math/Matrix.hpp"

namespace MathLib {
    struct Event : Printable {
        enum class Type : uint8_t {
            None,
            Quit,
            KeyPressed,
            MousePressed,
        };
        enum class MouseButton : uint8_t {
            None = 0,
            Left,
            Middle,
            Right,
            Button4,
            Button5,
        };
        size_t mouseX;
        size_t mouseY;
        Type type;
        MouseButton mouseButton;
        bool pressed;
        char key;

        Event(Type type = Type::None);
        Event(char key, bool pressed);
        Event(size_t mouseX, size_t mouseY, MouseButton button, bool pressed);
        Event(size_t mouseX, size_t mouseY);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const Event& other) const;
        [[nodiscard]] bool operator!=(const Event& other) const;
    };
}

#endif