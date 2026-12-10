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

#ifndef MathLib_Buffer_H
#define MathLib_Buffer_H
#include "Interfaces/Sequence/Collection.hpp"

namespace MathLib {
    [[noreturn]] void Panic(const char*);
    template <typename T>
    struct Buffer : Collection<T> {
        Buffer(void) : buffer(nullptr), size(0) {}
        Buffer(size_t size) : buffer(size ? new T[size] : nullptr), size(size) {}
        Buffer(const T* arr, size_t size) : Buffer(size) {
            for (size_t i = 0; i < size; i++) this->AtUnsafe(i) = arr[i];
        }
        Buffer(const Buffer<T>& other) : Buffer(other.size) {
            if (!size) return;
            if (!buffer || !other.buffer) Panic("Buffer allocation failed");
            for (size_t i = 0; i < size; i++) buffer[i] = other.buffer[i];
        }
        Buffer(Buffer<T>&& other) : buffer(other.buffer), size(other.size) {
            other.buffer = nullptr;
            other.size = 0;
        }
        virtual ~Buffer(void) override {
            if (buffer) delete [] buffer;
        }
        [[nodiscard]] virtual bool Add(const T& val) override {
            T* tmp = new T[size + 1];
            if (!tmp) return false;
            for (size_t i = 0; i < size; i++) tmp[i] = buffer[i];
            tmp[size++] = val;
            if (buffer) delete [] buffer;
            buffer = tmp;
            return true;
        }
        [[nodiscard]] virtual bool Reset(void) override {
            if (buffer) delete [] buffer;
            buffer = nullptr;
            size = 0;
            return true;
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return size;
        }
        [[nodiscard]] virtual T* GetValue(void) override {
            return buffer;
        }
        [[nodiscard]] virtual const T* GetValue(void) const override {
            return buffer;
        }
        Buffer<T>& operator=(const Buffer<T>& other) {
            if (buffer) delete [] buffer;
            size = other.size;
            if (!size) {
                buffer = nullptr;
                return *this;
            }
            buffer = new T[size];
            if (!buffer || !other.buffer) Panic("Buffer allocation failed");
            for (size_t i = 0; i < size; i++) buffer[i] = other.buffer[i];
            return *this;
        }
        Buffer<T>& operator=(Buffer<T>&& other) {
            if (buffer) delete [] buffer;
            buffer = other.buffer;
            size = other.size;
            other.buffer = nullptr;
            other.size = 0;
            if (buffer && !size) {
                delete [] buffer;
                buffer = nullptr;
            }
            return *this;
        }

        protected:
        T* buffer;
        size_t size;
    };
}

#endif