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

#ifndef MathLib_Interfaces_ComparisionFunction_H
#define MathLib_Interfaces_ComparisionFunction_H
#include "Function.hpp"
#include <stdint.h>

namespace MathLib {
    enum class ComparisionFunctionType : uint8_t {
        Equal,
        NotEqual,
        LessThan,
        LessThanEqual,
        GreaterThan,
        GreaterThanEqual,
    };
    template <typename T>
    struct ComparisionFunction : Function<bool, T, T> {
        ComparisionFunction(ComparisionFunctionType type) : type(type) {}
        [[nodiscard]] virtual bool Invoke(T x, T y) const override {
            switch (type) {
                case ComparisionFunctionType::Equal: return x == y;
                case ComparisionFunctionType::NotEqual: return x != y;
                case ComparisionFunctionType::LessThan: return x < y;
                case ComparisionFunctionType::LessThanEqual: return x <= y;
                case ComparisionFunctionType::GreaterThan: return x > y;
                case ComparisionFunctionType::GreaterThanEqual: return x >= y;
                default: return false;
            }
        }
    
        private:
        ComparisionFunctionType type;
    };
}

#endif