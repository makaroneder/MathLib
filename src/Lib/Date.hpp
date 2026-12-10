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

#ifndef MathLib_Date_H
#define MathLib_Date_H
#include "Interfaces/Orderable.hpp"
#include "Interfaces/Printable.hpp"

namespace MathLib {
    struct Date;
    struct Date : Orderable<Date>, Printable {
        static constexpr size_t currentYear = 2026;
        static constexpr uint8_t monthDays[] = {
            31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31,
        };
        size_t year;
        uint8_t month;
        uint8_t day;
        uint8_t hour;
        uint8_t minute;
        uint8_t second;

        Date(void);
        Date(uint8_t second, uint8_t minute, uint8_t hour, uint8_t day, uint8_t month, size_t year);
        [[nodiscard]] bool IsValid(void) const;
        [[nodiscard]] bool IsLeapYear(void) const;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] virtual bool LessThanEqual(const Date& other) const override;
    };
}

#endif