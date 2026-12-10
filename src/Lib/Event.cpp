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

#include "Event.hpp"

namespace MathLib {
    Event::Event(Type type) : mouseX(0), mouseY(0), type(type), mouseButton(MouseButton::None), pressed(), key() {}
    Event::Event(char key, bool pressed) : mouseX(0), mouseY(0), type(Type::KeyPressed), mouseButton(MouseButton::None), pressed(pressed), key(key) {}
    Event::Event(size_t mouseX, size_t mouseY, MouseButton button, bool pressed) : mouseX(mouseX), mouseY(mouseY), type(Type::MousePressed), mouseButton(button), pressed(pressed), key() {}
    Event::Event(size_t mouseX, size_t mouseY) : Event(mouseX, mouseY, MouseButton::None, false) {}
    String Event::ToString(const Sequence<char>& padding) const {
        switch (type) {
            case Event::Type::None: return CollectionToString(padding) + "None";
            case Event::Type::Quit: return CollectionToString(padding) + "Quit";
            case Event::Type::KeyPressed: return CollectionToString(padding) + (pressed ? "Pressed" : "Released") + " '" + (key == '\n' ? "\\n" : String(key)) + '\'';
            case Event::Type::MousePressed: {
                String ret = CollectionToString(padding) + (pressed ? "Pressed" : "Released") + ' ';
                switch (mouseButton) {
                    case MouseButton::None: {
                        ret += "no";
                        break;
                    }
                    case MouseButton::Left: {
                        ret += "left";
                        break;
                    }
                    case MouseButton::Middle: {
                        ret += "middle";
                        break;
                    }
                    case MouseButton::Right: {
                        ret += "right";
                        break;
                    }
                    case MouseButton::Button4: {
                        ret += "4";
                        break;
                    }
                    case MouseButton::Button5: {
                        ret += "5";
                        break;
                    }
                    default: ret += "unknown";
                }
                return ret + " button at [" + MathLib::ToString(mouseX, 10) + ", " + MathLib::ToString(mouseY, 10) + ']';
            }
            default: return CollectionToString(padding) + "Unknown";
        }
    }
    bool Event::operator==(const Event& other) const {
        return type == other.type && mouseButton == other.mouseButton && pressed == other.pressed && key == other.key && mouseX == other.mouseX && mouseY == other.mouseY;
    }
    bool Event::operator!=(const Event& other) const {
        return !(*this == other);
    }
}