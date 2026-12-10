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
#ifndef PageFault_H
#define PageFault_H
#include "Exception.hpp"

struct PageFaultErrorCode {
    bool present : 1;
    bool write : 1;
    bool user : 1;
    bool reservedWrite : 1;
    bool instructionFetch : 1;
    bool protectionKey : 1;
    bool shadowStack : 1;
    bool softwareGuardExtensions : 1;

    [[nodiscard]] MathLib::String ToString(const MathLib::String& padding = "") const;
} __attribute__((packed));
struct PageFault : Exception {
    PageFault(void);
    [[nodiscard]] virtual MathLib::String GetPanicMessage(uintptr_t error) const override;
};

#endif
#endif