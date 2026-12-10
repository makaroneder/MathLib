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

#ifndef MathLib_Interfaces_Iterator_H
#define MathLib_Interfaces_Iterator_H
#include "../Allocator/Allocatable.hpp"

namespace MathLib {
    template <typename T>
    struct Iterator : Allocatable {
        Iterator(T* data) : data(data) {}
        [[nodiscard]] T& operator*(void) const {
            return *data;
        }
        [[nodiscard]] T* operator->(void) {
            return data;
        }
        Iterator<T>& operator++(void) {
            data++;
            return *this;
        }
        Iterator<T> operator++(int) {
            Iterator<T> tmp = *this;
            data++;
            return tmp;
        }
        [[nodiscard]] bool operator==(const Iterator<T>& other) const {
            return data == other.data;
        }
        [[nodiscard]] bool operator!=(const Iterator<T>& other) const {
            return data != other.data;
        }

        private:
        T* data;
    };
}

#endif