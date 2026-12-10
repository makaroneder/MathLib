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

#ifdef __x86_64__
#ifndef PS2Keyboard_H
#define PS2Keyboard_H
#include "PS2Device.hpp"

struct PS2Keyboard : PS2Device {
    PS2Keyboard(bool second);
    virtual ~PS2Keyboard(void) override;
    virtual void OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) override;

    private:
    bool leftShift;
    bool rightShift;
    bool capslock;

    enum class SpecialCodes : uint8_t {
        LeftShift = 0x2a,
        RightShift = 0x36,
        Capslock = 0x3a,
    };
    static constexpr const char scanCodeSet1[] = {
        '\0', '\0', '1', '2',
        '3', '4', '5', '6',
        '7', '8', '9', '0',
        '-', '=', '\b', '\t',
        'q', 'w', 'e', 'r',
        't', 'y', 'u', 'i',
        'o', 'p', '[', ']',
        '\n', '\0', 'a', 's',
        'd', 'f', 'g', 'h',
        'j', 'k', 'l', ';',
        '\'', '`', '\0', '\\',
        'z', 'x', 'c', 'v',
        'b', 'n', 'm', ',',
        '.', '/', '\0', '*',
        '\0', ' ',
    };
};

#endif
#endif