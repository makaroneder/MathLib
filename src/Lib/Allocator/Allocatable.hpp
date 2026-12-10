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

#ifndef MathLib_Allocator_Allocatable_H
#define MathLib_Allocator_Allocatable_H
#include <stddef.h>

namespace MathLib {
    struct Allocatable {
        virtual ~Allocatable(void);
        [[nodiscard]] static void* operator new(size_t size);
        [[nodiscard]] static void* operator new[](size_t size);
        static void operator delete(void* ptr);
        static void operator delete[](void* ptr);
    };
}

#endif