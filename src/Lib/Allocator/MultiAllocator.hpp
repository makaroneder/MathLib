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

#ifndef MathLib_Allocator_Multi_H
#define MathLib_Allocator_Multi_H
#include "Allocator.hpp"

namespace MathLib {
    struct MultiAllocator : Allocator {
        MultiAllocator(void);
        MultiAllocator(Allocator* allocator);
        MultiAllocator(Allocator* allocator1, Allocator* allocator2);
        MultiAllocator(MultiAllocator&& other);
        MultiAllocator(const MultiAllocator& other) = delete;
        virtual ~MultiAllocator(void) override;
        MultiAllocator& operator=(const MultiAllocator& other) = delete;
        MultiAllocator& operator=(MultiAllocator&& other);
        [[nodiscard]] virtual void* Alloc(size_t size) override;
        [[nodiscard]] virtual bool Dealloc(void* ptr) override;
        [[nodiscard]] virtual size_t GetFreeMemory(void) const override;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] bool AddAllocator(Allocator* allocator);

        private:
        Allocator* allocator1;
        Allocator* allocator2;
    };
}

#endif