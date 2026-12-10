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

#ifndef MathLib_Expected_H
#define MathLib_Expected_H
#include "Host.hpp"

namespace MathLib {
    template <typename T>
    struct Expected : Collection<T>, Printable {
        Expected(void) : value(T()), hasValue(false) {}
        Expected(const T& value) : value(value), hasValue(true) {}
        [[nodiscard]] T GetOr(const T& alternative) const {
            return hasValue ? value : alternative;
        }
        [[nodiscard]] T Get(const Sequence<char>& panicStr) const {
            if (hasValue) return value;
            Panic(panicStr);
        }
        [[nodiscard]] T Get(const char* panicStr = "Expected value doesn't exist") const {
            if (hasValue) return value;
            Panic(panicStr);
        }
        [[nodiscard]] bool HasValue(void) const {
            return hasValue;
        }
        template <typename F>
        [[nodiscard]] Expected<F> Convert(void) const {
            return hasValue ? Expected<F>((F)value) : Expected<F>();
        }
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override {
            return CollectionToString(padding) + (hasValue ? Formatter<T>::ToString(Get()) : "No value");
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return hasValue;
        }
        [[nodiscard]] virtual bool Add(const T& x) override {
            if (hasValue) return false;
            value = x;
            hasValue = true;
            return true;
        }
        [[nodiscard]] virtual bool Reset(void) override {
            value = T();
            hasValue = false;
            return true;
        }
        [[nodiscard]] virtual T* GetValue(void) override {
            return &value;
        }
        [[nodiscard]] virtual const T* GetValue(void) const override {
            return &value;
        }

        private:
        T value;
        bool hasValue;
    };
}

#endif