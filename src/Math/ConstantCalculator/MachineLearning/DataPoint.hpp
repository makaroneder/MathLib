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

#ifndef DataPoint_H
#define DataPoint_H
#include "Formula.hpp"

struct DataPoint;
struct DataPoint : MathLib::Comparable<DataPoint> {
    Formula input;
    Formula output;

    DataPoint(void);
    DataPoint(const Formula& input, const Formula& output);
    [[nodiscard]] virtual bool Equals(const DataPoint& other) const override;
};

#endif