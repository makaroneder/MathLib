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
#ifndef PIT_H
#define PIT_H
#include "InterruptTimer.hpp"

struct PIT : InterruptTimer {
    enum class Ports : uint16_t {
        Channel0 = 0x40,
        Channel1,
        Channel2,
        CommandRegister,
    };
    enum class Channel : uint8_t {
        Channel0 = 0,
        Channel1,
        Channel2,
        ReadBackCommand,
    };
    enum class AccessMode : uint8_t {
        LatchCountValueCommand = 0,
        LowByteOnly,
        HighByteOnly,
        LowAndHighByte,
    };
    enum class OperatingMode : uint8_t {
        InterruptOnTerminalCount = 0,
        ReTriggerableOneShot,
        RateGenerator,
        SquareWaveGenerator,
        SoftwareTriggeredStrobe,
        HardwareTriggeredStrobe,
    };
    static constexpr size_t baseFrequency = 1193182;

    PIT(void);
    virtual ~PIT(void) override;
    [[nodiscard]] virtual MathLib::num_t GetFrequency(void) const override;
    [[nodiscard]] virtual bool SetFrequency(MathLib::num_t frequency) override;

    private:
    [[nodiscard]] size_t GetReloadValue(void) const;
    [[nodiscard]] bool SetReloadValue(size_t value);
};

#endif
#endif