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
#ifndef CMOS_H
#define CMOS_H
#include <Interfaces/Printable.hpp>

struct CMOSFloppyData : MathLib::Printable {
    uint8_t data;

    CMOSFloppyData(uint8_t data);
    [[nodiscard]] uint8_t GetMaster(void) const;
    [[nodiscard]] uint8_t GetSlave(void) const;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;
};
struct CMOS {
    enum class Register : uint8_t {
        RTCSeconds = 0x00,
        RTCMinutes = 0x02,
        RTCHours = 0x04,
        RTCWeekday = 0x06,
        RTCDay,
        RTCMonth,
        RTCYear,
        StatusRegisterA,
        StatusRegisterB,
        StatusRegisterC,
        FloppyData = 0x10,
    };
    CMOS(bool nmi_);
    CMOSFloppyData GetFloppyData(void) const;
    void SetNMI(bool nmi_);

    protected:
    [[nodiscard]] uint8_t Read(Register reg) const;
    void Write(Register reg, uint8_t value);

    private:
    void AccessRegister(Register reg) const;
    bool nmi;
};
extern CMOS* cmos;

#endif
#endif