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

#ifndef Freestanding
#ifndef MathLib_Libc_HostCollection_H
#define MathLib_Libc_HostCollection_H
#include "../Interfaces/Sequence/Collection.hpp"
#include <vector>

namespace MathLib {
    template <typename T>
    struct HostCollection : Collection<T> {
        HostCollection(void) {}
        HostCollection(const std::vector<T>& arr) : buffer(arr) {}
        HostCollection(size_t size) : buffer(std::vector<T>(size)) {}
        HostCollection(const T* arr, size_t size) {
            buffer.reserve(size);
            for (size_t i = 0; i < size; i++) buffer.push_back(arr[i]);
        }
        [[nodiscard]] virtual bool Add(const T& val) override {
            buffer.push_back(val);
            return true;
        }
        [[nodiscard]] virtual bool Reset(void) override {
            buffer.clear();
            return true;
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return buffer.size();
        }
        [[nodiscard]] virtual T* GetValue(void) override {
            return buffer.data();
        }
        [[nodiscard]] virtual const T* GetValue(void) const override {
            return buffer.data();
        }
        [[nodiscard]] bool Add(T&& val) {
            buffer.push_back(val);
            return true;
        }
        template <typename... Args>
        [[nodiscard]] bool CreateAndAdd(Args&&... args) {
            buffer.emplace_back(args...);
            return true;
        }
        [[nodiscard]] std::vector<T> ToVector(void) const {
            return buffer;
        }

        private:
        std::vector<T> buffer;
    };
}

#endif
#endif