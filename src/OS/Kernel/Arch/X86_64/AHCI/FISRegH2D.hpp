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
#ifndef FISRegH2D_H
#define FISRegH2D_H
#include <stdint.h>

enum class FISType : uint8_t {
    RegH2D = 0x27,
};
struct FISRegH2D {
    FISType type;
    uint8_t portMultiplier : 4;
    uint8_t reserved1 : 3;
    uint8_t commandControl : 1;
    uint8_t command;
    uint8_t featureLow;
    uint8_t lba0;
    uint8_t lba1;
    uint8_t lba2;
    uint8_t deviceReg;
    uint8_t lba3;
    uint8_t lba4;
    uint8_t lba5;
    uint8_t featureHigh;
    uint16_t count;
    uint8_t isoCommandCompletion;
    uint8_t control;
    uint32_t reserved2;
};

#endif
#endif