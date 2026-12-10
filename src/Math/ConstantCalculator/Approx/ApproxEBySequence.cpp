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

#include "ApproxEBySequence.hpp"
#include "../Thread.hpp"
#include <Interfaces/FunctionPointer.hpp>

void ApproxEBySequenceUnit(MathLib::NaturalNumber start, MathLib::NaturalNumber end, ApproxEBySequenceUnitReturnValue* ret) {
    for (MathLib::NaturalNumber i = start; i < end;) {
        ret->ret += MathLib::RationalNumber(MathLib::NaturalNumber::FromT<uint8_t>(1), ret->factorial);
        ret->factorial *= ++i;
    }
}
void ApproxEBySequenceMultiUnit(MathLib::NaturalNumber start, MathLib::NaturalNumber end, ApproxEBySequenceUnitReturnValue* ret) {
    const size_t threadCount = std::thread::hardware_concurrency();
    const MathLib::NaturalNumber dt = (end - start).Get("End is greater than start") / MathLib::NaturalNumber::FromT<size_t>(threadCount);
    Thread<MathLib::NaturalNumber, MathLib::NaturalNumber, ApproxEBySequenceUnitReturnValue*> threads[threadCount];
    ApproxEBySequenceUnitReturnValue values[threadCount];
    MathLib::NaturalNumber i = start;
    const MathLib::FunctionPointer<void, MathLib::NaturalNumber, MathLib::NaturalNumber, ApproxEBySequenceUnitReturnValue*> func = MathLib::FunctionPointer<void, MathLib::NaturalNumber, MathLib::NaturalNumber, ApproxEBySequenceUnitReturnValue*>(&ApproxEBySequenceUnit);
    for (size_t thread = 0; thread < threadCount; thread++) {
        const MathLib::NaturalNumber tmp = i;
        i += dt;
        threads[thread].Run(func, tmp, i, &values[thread]);
    }
    for (size_t thread = 0; thread < threadCount; thread++) {
        threads[thread].Join();
        ret->ret += values[thread].ret * MathLib::RationalNumber(MathLib::NaturalNumber::FromT<uint8_t>(1), ret->factorial);
        ret->factorial *= values[thread].factorial;
    }
}
MathLib::RationalNumber ApproxEBySequence(MathLib::NaturalNumber limit) {
    ApproxEBySequenceUnitReturnValue ret;
    ApproxEBySequenceMultiUnit(MathLib::NaturalNumber(), limit, &ret);
    return ret.ret;
}