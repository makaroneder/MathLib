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

#ifndef MathLib_Allocator_Buffer_H
#define MathLib_Allocator_Buffer_H
#include "Allocator.hpp"
#include "../Interfaces/Saveable.hpp"

namespace MathLib {
    struct BufferAllocator : Allocator, Saveable, ByteDevice {
        BufferAllocator(void* buffer, size_t size);
        BufferAllocator(Allocator* allocator, size_t size);
        virtual ~BufferAllocator(void) override;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual size_t ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) override;
        [[nodiscard]] void* GetBuffer(void) const;

        protected:
        void* buffer;
        size_t size;

        private:
        Allocator* allocator;
    };
}

#endif