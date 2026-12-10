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

#ifndef ConstantDiscreteMeasure_H
#define ConstantDiscreteMeasure_H
#include "DiscreteMeasure.hpp"

namespace MathLib {
    template <typename T>
    struct ConstantDiscreteMeasure : DiscreteMeasure<T> {
        ConstantDiscreteMeasure(const Set<T>& events, const T& measure) : DiscreteMeasure<T>(events), measure(measure) {}
        virtual T MassFunction(const T&) const override {
            return measure;
        }

        private:
        T measure;
    };
}

#endif