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
#include "../../../KernelRenderer.hpp"
#include "PS2Keyboard.hpp"

PS2Keyboard::PS2Keyboard(bool second) : PS2Device(second), leftShift(false), rightShift(false), capslock(false) {
    MathLib::Expected<uint8_t> tmp = SendCommand(0xf0);
    if (!tmp.HasValue() || tmp.Get() != (uint8_t)Response::Acknowledge) MathLib::Panic("Failed to set scan code set");
    tmp = SendCommand(0b01);
    if (!tmp.HasValue() || tmp.Get() != (uint8_t)Response::Acknowledge) MathLib::Panic("Failed to set scan code set");
    if (!RegisterDevice(true)) MathLib::Panic("Failed to register IRQ");
}
PS2Keyboard::~PS2Keyboard(void) {
    if (!RegisterDevice(false)) MathLib::Panic("Failed to unregister IRQ");
}
void PS2Keyboard::OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) {
    PS2Device::OnInterrupt(interrupt, regs, error);
    uint8_t code = Read().Get("Failed to read keyboard scancode");
    bool pressed = true;
    if (code > 0x80) {
        pressed = false;
        code -= 0x80;
    }
    char key = '\0';
    if (code == (uint8_t)SpecialCodes::LeftShift) leftShift = pressed;
    else if (code == (uint8_t)SpecialCodes::RightShift) rightShift = pressed;
    else if (code == (uint8_t)SpecialCodes::Capslock && pressed) capslock = !capslock;
    else if (code < SizeOfArray(scanCodeSet1)) key = scanCodeSet1[code];
    if (key && (leftShift || rightShift || capslock)) key = MathLib::ToUpper(key);
    if (leftShift || rightShift) {
        switch (key) {
            case '1': {
                key = '!';
                break;
            }
            case '2': {
                key = '@';
                break;
            }
            case '3': {
                key = '#';
                break;
            }
            case '4': {
                key = '$';
                break;
            }
            case '5': {
                key = '%';
                break;
            }
            case '6': {
                key = '^';
                break;
            }
            case '7': {
                key = '&';
                break;
            }
            case '8': {
                key = '*';
                break;
            }
            case '9': {
                key = '(';
                break;
            }
            case '0': {
                key = ')';
                break;
            }
            case '`': {
                key = '~';
                break;
            }
            case '-': {
                key = '_';
                break;
            }
            case '+': {
                key = '=';
                break;
            }
            case '[': {
                key = '{';
                break;
            }
            case ']': {
                key = '}';
                break;
            }
            case '\\': {
                key = '|';
                break;
            }
            case ';': {
                key = ':';
                break;
            }
            case '\'': {
                key = '"';
                break;
            }
            case ',': {
                key = '<';
                break;
            }
            case '.': {
                key = '>';
                break;
            }
            case '/': {
                key = '?';
                break;
            }
            default: break;
        }
    }
    if (key && renderer && !renderer->AddEvent(MathLib::Event(key, pressed))) MathLib::Panic("Failed to add keyboard event");
}

#endif