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

#ifndef MathLib_Executable_Data_H
#define MathLib_Executable_Data_H
#include "ExecutableSegment.hpp"

namespace MathLib {
    struct ExecutableData : ExecutableSegment {
        uint64_t entry;

        ExecutableData(void);
        ExecutableData(uint64_t address, const Array<uint8_t>& data, uint64_t entry);
        ExecutableData(uint64_t start, uint64_t end, uint64_t entry);
        [[nodiscard]] bool LoadSegment(const ExecutableSegment& segment);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
    };
}

#endif