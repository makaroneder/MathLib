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
#ifndef RTC_H
#define RTC_H
#include "CMOS.hpp"
#include "InterruptTimer.hpp"
#include "../../DateKeeper.hpp"

struct RTC : CMOS, DateKeeper, InterruptTimer {
    RTC(bool nmi_, Register centuryRegister = (Register)0);
    virtual ~RTC(void) override;
    virtual void OnInterrupt(uintptr_t interrupt, Registers* regs, uintptr_t error) override;
    [[nodiscard]] virtual MathLib::num_t GetFrequency(void) const override;
    [[nodiscard]] virtual bool SetFrequency(MathLib::num_t frequency) override;
    [[nodiscard]] virtual MathLib::Date GetDate(void) const override;
    virtual void SetDate(const MathLib::Date& date) override;

    private:
    Register centuryRegister;

    [[nodiscard]] bool IsUpdating(void) const;
    [[nodiscard]] uint8_t GetRate(void) const;
    [[nodiscard]] bool SetRate(uint8_t rate);
};

#endif
#endif