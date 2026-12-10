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

#ifndef MathLib_Interfaces_SharedPointer_H
#define MathLib_Interfaces_SharedPointer_H
#include "../Utils.hpp"

namespace MathLib {
    template <typename T>
    struct SharedPointer : Allocatable {
        SharedPointer(T* value = nullptr) : value(value), count(new size_t(1)) {}
        SharedPointer(T value) : SharedPointer(new T(value)) {}
        virtual ~SharedPointer(void) override {
            if (--(*count)) return;
            delete count;
            if (value) delete value;
        }
        SharedPointer<T>& operator=(const SharedPointer<T>& other) {
            value = other.value;
            count = other.count;
            (*count)++;
            return *this;
        }
        [[nodiscard]] bool IsNull(void) const {
            return !value;
        }
        [[nodiscard]] T Get(const Sequence<char>& panicStr) const {
            if (value) return *value
            Panic(panicStr);
        }
        [[nodiscard]] T Get(const char* panicStr = "Shared null pointer dereference detected") const {
            if (value) return *value
            Panic(panicStr);
        }
        [[nodiscard]] T& Get(const Sequence<char>& panicStr) {
            if (value) return *value
            Panic(panicStr);
        }
        [[nodiscard]] T& Get(const char* panicStr = "Shared null pointer dereference detected") {
            if (value) return *value
            Panic(panicStr);
        }
        [[nodiscard]] T& operator*() {
            return Get();
        }
        [[nodiscard]] T* operator->() {
            return value;
        }

        private:
        T* value;
        size_t* count;
    };
}

#endif