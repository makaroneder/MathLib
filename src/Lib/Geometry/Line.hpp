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

#ifndef MathLib_Geometry_Line_H
#define MathLib_Geometry_Line_H
#include "../Math/Vector.hpp"

namespace MathLib {
    template <typename T>
    struct Line : Allocatable {
        Matrix<T> start;
        Matrix<T> end;

        Line(const Matrix<T>& s = CreateVector<T>(0, 0, 0), const Matrix<T>& e = CreateVector<T>(0, 0, 0)) : start(s), end(e) {}
        [[nodiscard]] bool operator==(const Line<T>& other) const {
            return start == other.start && end == other.end;
        }
        [[nodiscard]] bool operator!=(const Line<T>& other) const {
            return !(*this == other);
        }
    };
    template <typename T, typename F>
    [[nodiscard]] Line<F> ConvertLine(const Line<T>& line) {
        return Line<F>(ConvertMatrix<T, F>(line.start), ConvertMatrix<T, F>(line.end));
    }
}

#endif