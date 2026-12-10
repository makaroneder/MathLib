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

#ifndef MathLib_Interfaces_Sequence_ByteArray_H
#define MathLib_Interfaces_Sequence_ByteArray_H
#include "../Saveable.hpp"

namespace MathLib {
    struct ByteArray : Collection<uint8_t>, ByteDevice, Saveable, Printable {
        ByteArray(void);
        ByteArray(size_t size);
        ByteArray(const Sequence<uint8_t>& sequence);
        ByteArray(ByteDevice& device);
        template <typename T>
        static ByteArray ToByteArray(const T& value) {
            ByteArray ret = ByteArray(sizeof(T));
            const uint8_t* buff = (const uint8_t*)&value;
            for (size_t i = 0; i < sizeof(T); i++) ret.AtUnsafe(i) = buff[i];
            return ret;
        }
        template <typename T>
        static ByteArray ToByteArray(const Sequence<T>& sequence) {
            const size_t size = sequence.GetSize();
            ByteArray ret = ByteArray(size * sizeof(T));
            for (size_t i = 0; i < size; i++) {
                const T tmp = sequence.AtUnsafe(i);
                const uint8_t* buff = (const uint8_t*)&tmp;
                for (size_t j = 0; j < sizeof(T); j++) ret.AtUnsafe(i * sizeof(T) + j) = buff[j];
            }
            return ret;
        }
        template <typename T>
        [[nodiscard]] Expected<T> AsT(void) const {
            if (array.GetSize() != sizeof(T)) return Expected<T>();
            uint8_t buff[sizeof(T)];
            for (size_t i = 0; i < sizeof(T); i++) buff[i] = array.AtUnsafe(i);
            return *(const T*)buff;
        }
        template <typename T>
        [[nodiscard]] Expected<T> AsT(size_t position) const {
            if (array.GetSize() < position + sizeof(T)) return Expected<T>();
            uint8_t buff[sizeof(T)];
            for (size_t i = 0; i < sizeof(T); i++) buff[i] = array.AtUnsafe(position + i);
            return *(const T*)buff;
        }
        [[nodiscard]] Array<uint8_t> GetArray(void) const;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual size_t ReadPositionedSizedBuffer(void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual size_t WritePositionedSizedBuffer(const void* buffer, size_t size, size_t position) override;
        [[nodiscard]] virtual bool Add(const uint8_t& val) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual uint8_t* GetValue(void) override;
        [[nodiscard]] virtual const uint8_t* GetValue(void) const override;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        Array<uint8_t> array;
    };
}

#endif