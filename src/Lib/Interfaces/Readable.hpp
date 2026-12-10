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

#ifndef MathLib_Interfaces_Readable_H
#define MathLib_Interfaces_Readable_H
#include "../Expected.hpp"

namespace MathLib {
    struct Readable : Allocatable {
        [[nodiscard]] virtual size_t ReadSizedBuffer(void* buffer, size_t size) = 0;
        [[nodiscard]] virtual bool Skip(size_t size) = 0;
        [[nodiscard]] bool ReadBuffer(void* buffer, size_t size);
        [[nodiscard]] Expected<char> Getc(void);
        [[nodiscard]] String ReadUntil(char end);
        template <typename T>
        [[nodiscard]] bool Read(T& value) {
            return ReadBuffer(&value, sizeof(T));
        }
        template <typename T>
        [[nodiscard]] Expected<T> Read(void) {
            T ret;
            return Read<T>(ret) ? Expected<T>(ret) : Expected<T>();
        }
        template <typename T>
        [[nodiscard]] bool ReadCollection(Collection<T>& sequence) {
            return ReadBuffer(sequence.GetValue(), sequence.GetSize() * sizeof(T));
        }
        template <typename T>
        [[nodiscard]] bool ReadBigEndian16(T& value) {
            if (sizeof(T) != sizeof(uint16_t) || !Read<T>(value)) return false;
            value = (T)SwapEndian16((uint16_t)value);
            return true;
        }

        protected:
        [[nodiscard]] bool DefaultSkip(size_t size);
    };
}

#endif