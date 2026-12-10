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

#ifndef MathLib_Interfaces_ByteDevice_H
#define MathLib_Interfaces_ByteDevice_H
#include "../SeekMode.hpp"
#include "RWDevice.hpp"

namespace MathLib {
    struct ByteDevice : RWDevice {
        ByteDevice(void);
        [[nodiscard]] virtual size_t GetSize(void) const = 0;
        [[nodiscard]] virtual size_t ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) = 0;
        [[nodiscard]] virtual size_t WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) = 0;
        [[nodiscard]] virtual size_t ReadSizedBuffer(void* buffer, size_t size) override;
        [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) override;
        [[nodiscard]] virtual bool Skip(size_t size) override;
        [[nodiscard]] bool ReadPositionedBuffer(void* buffer, size_t size, size_t position);
        [[nodiscard]] bool WritePositionedBuffer(const void* buffer, size_t size, size_t position);
        [[nodiscard]] bool Seek(ssize_t offset, SeekMode mode);
        [[nodiscard]] size_t Tell(void) const;
        [[nodiscard]] size_t GetSizeLeft(void) const;
        [[nodiscard]] bool CopyTo(Writable& dst);
        template <typename T>
        [[nodiscard]] Array<T> ReadAll(void) {
            const size_t size = GetSizeLeft();
            if (size % sizeof(T)) return Array<T>();
            Array<T> ret = size / sizeof(T);
            return ReadCollection<T>(ret) ? ret : Array<T>();
        }
        template <typename T>
        [[nodiscard]] bool ReadPositioned(T& value, size_t position) {
            return ReadPositionedBuffer(&value, sizeof(T), position);
        }
        template <typename T>
        [[nodiscard]] bool WritePositioned(const T& value, size_t position) {
            return WritePositionedBuffer(&value, sizeof(T), position);
        }
        template <typename T>
        [[nodiscard]] Expected<T> ReadPositioned(size_t position) {
            T ret;
            return ReadPositioned<T>(ret, position) ? Expected<T>(ret) : Expected<T>();
        }
        template <typename T>
        [[nodiscard]] bool ReadPositionedCollection(Collection<T>& sequence, size_t position) {
            return ReadPositionedBuffer(sequence.GetValue(), sequence.GetSize() * sizeof(T), position);
        }

        private:
        size_t position;
    };
}

#endif