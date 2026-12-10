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

#ifndef MathLib_SingleTypePair_H
#define MathLib_SingleTypePair_H
#include "Interfaces/Sequence/NonLinearCollection.hpp"
#include "Pair.hpp"

namespace MathLib {
    template <typename T>
    struct SingleTypePair : Pair<T, T>, NonLinearCollection<T> {
        using Pair<T, T>::operator==;
        using Pair<T, T>::operator!=;
        SingleTypePair(void) {}
        SingleTypePair(const T& first, const T& second) : Pair<T, T>(first, second) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return 2;
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return index ? this->second : this->first;
        }
        [[nodiscard]] virtual T& AtUnsafe(size_t index) override {
            return index ? this->second : this->first;
        }
        [[nodiscard]] virtual bool Add(const T&) override {
            return false;
        }
        [[nodiscard]] virtual bool Reset(void) override {
            return false;
        }
    };
}

#endif