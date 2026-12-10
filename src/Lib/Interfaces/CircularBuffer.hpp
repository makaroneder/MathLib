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

#ifndef MathLib_Interfaces_CircularBuffer_H
#define MathLib_Interfaces_CircularBuffer_H
#include "../Typedefs.hpp"

namespace MathLib {
    template <typename T>
    struct CircularBuffer {
        CircularBuffer(size_t size) : data(size), readPosition(0), writePosition(0) {}
        CircularBuffer(const Sequence<T>& data) : data(CollectionToArray<T>(data)), readPosition(0), writePosition(0) {}
        [[nodiscard]] T Get(void) {
            const T ret = data.At(readPosition);
            readPosition = (readPosition + 1) % data.GetSize();
            return ret;
        }
        void Set(const T& value) {
            data.At(writePosition) = value;
            writePosition = (writePosition + 1) % data.GetSize();
        }
        void SetPosition(size_t position, bool read) {
            position %= data.GetSize();
            if (read) readPosition = position;
            else writePosition = position;
        }

        private:
        Array<T> data;
        size_t readPosition;
        size_t writePosition;
    };
}

#endif