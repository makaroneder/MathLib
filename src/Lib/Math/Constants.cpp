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

#include "Constants.hpp"
#include "Log.hpp"

namespace MathLib {
    #ifdef M_PIl
    const num_t pi = M_PIl;
    #else
    #ifdef M_PI
    const num_t pi = M_PI;
    #else
    const num_t pi = 3.141592653589793;
    #endif
    #endif
    #ifdef M_El
    const num_t e = M_El;
    #else
    #ifdef M_E
    const num_t e = M_E;
    #else
    const num_t e = 2.718281828459045;
    #endif
    #endif
    #ifdef M_LN2l
    const num_t ln2 = M_LN2l;
    #else
    #ifdef M_LN2
    const num_t ln2 = M_LN2;
    #else
    const num_t ln2 = 0.693147180559945;
    #endif
    #endif
}