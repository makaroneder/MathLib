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
#ifndef PS2Mouse_H
#define PS2Mouse_H
#include "PS2Device.hpp"
#include <Math/Matrix.hpp>

enum class Packet0Bits : uint8_t {
    LeftButton = 0,
    RightButton,
    MiddleButton,
    Always1,
    NegativeX,
    NegativeY,
    OverflowX,
    OverflowY,
};
enum class Packet3Bits : uint8_t {
    Wheel0 = 0,
    Wheel1,
    Wheel2,
    Wheel3,
    Button4,
    Button5,
    Reserved1,
    Reserved2,
};
enum class WheelData : uint8_t {
    None = 0,
    Up,
    Right,
    Left = 0xe,
    Down,
};
struct PS2Mouse : PS2Device {
    static constexpr const uint8_t validSampleRates[] = {
        10, 20, 40, 60, 80, 100, 200,
    };
    enum class Type {
        Normal,
        ZAxis,
        MoreButtons,
    };

    PS2Mouse(bool second);
    virtual ~PS2Mouse(void) override;
    virtual void OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) override;
    [[nodiscard]] bool SetSampleRate(uint8_t sampleRate);

    private:
    Type type;
    MathLib::Matrix<ssize_t> position;
    uint8_t packet;
    uint8_t packets[4];
    bool leftButton;
    bool rightButton;
    bool middleButton;
    bool button4;
    bool button5;
};

#endif
#endif