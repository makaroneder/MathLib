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

#ifndef MathLib_Interfaces_Sequence_LinkedList_H
#define MathLib_Interfaces_Sequence_LinkedList_H
#include "NonLinearCollection.hpp"

namespace MathLib {
    template <typename T>
    struct LinkedList : NonLinearCollection<T> {
        LinkedList(void) : data(), next(nullptr) {}
        LinkedList(const T& data) : data(data), next(nullptr) {}
        virtual ~LinkedList(void) override {
            if (next) delete next;
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return next ? next->GetSize() + 1 : 0;
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return index ? next->AtUnsafe(index - 1) : next->data;
        }
        [[nodiscard]] virtual T& AtUnsafe(size_t index) override {
            return index ? next->AtUnsafe(index - 1) : next->data;
        }
        [[nodiscard]] virtual bool Add(const T& value) override {
            if (next) return next->Add(value);
            next = new LinkedList<T>(value);
            return next;
        }
        [[nodiscard]] virtual bool Reset(void) override {
            if (next) delete next;
            next = nullptr;
            return true;
        }

        private:
        T data;
        LinkedList<T>* next;
    };
}

#endif