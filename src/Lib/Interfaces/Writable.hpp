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

#ifndef MathLib_Interfaces_Writable_H
#define MathLib_Interfaces_Writable_H
#include "../Expected.hpp"

namespace MathLib {
    struct Writable : Allocatable {
        [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) = 0;
        [[nodiscard]] bool WriteBuffer(const void* buffer, size_t size);
        [[nodiscard]] bool Puts(const Collection<char>& str);
        [[nodiscard]] bool Puts(const Sequence<char>& str);
        [[nodiscard]] bool Puts(const char* str);
        [[nodiscard]] bool Puts(char chr);
        [[nodiscard]] bool WriteBigEndianBuffer16(const void* buffer, size_t size);
        [[nodiscard]] bool WriteBigEndian16(uint16_t value);
        template <typename T>
        [[nodiscard]] bool Write(const T& value) {
            return WriteBuffer(&value, sizeof(T));
        }
        template <typename T>
        [[nodiscard]] bool WriteCollection(const Collection<T>& sequence) {
            return WriteBuffer(sequence.GetValue(), sequence.GetSize() * sizeof(T));
        }
        template <typename T>
        [[nodiscard]] bool WriteSequence(const Sequence<T>& sequence) {
            const size_t size = sequence.GetSize();
            for (size_t i = 0; i < size; i++)
                if (!Write<T>(sequence.AtUnsafe(i))) return false;
            return true;
        }
        template <typename T>
        [[nodiscard]] bool WriteSizeAndBuffer(const void* buffer, T size) {
            return Write<T>(size) && WriteBuffer(buffer, size);
        }
    };
}

#endif