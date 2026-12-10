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

#include "DiscreteSineTransform1.hpp"
#include "DiscreteSineTransform2.hpp"
#include "DiscreteSineTransform3.hpp"
#include "DiscreteSineTransform4.hpp"
#include <Interfaces/Sequence/IdentitySequence.hpp>
#include <FileSystem/FileSystem.hpp>
#include <Logger.hpp>

template <typename T>
void TestTransform(const DiscreteTransform<T>& transform, const MathLib::Sequence<T>& input) {
    LogString(MathLib::ToString(MathLib::ToString<T>(transform.Transform(input))));
    LogChar('\n');
    LogString(MathLib::ToString(MathLib::ToString<T>(transform.CheckTransformation(input))));
    LogChar('\n');
    LogString(MathLib::BoolToString(transform.TestTransformation(input)));
    LogString("\n------------------------------------------------------------\n");
}
void Main(int, char**, MathLib::FileSystem&) {
    const MathLib::IdentitySequence<MathLib::num_t> identitySequence = MathLib::IdentitySequence<MathLib::num_t>(10);
    TestTransform<MathLib::num_t>(DiscreteSineTransform1<MathLib::num_t>(), identitySequence);
    TestTransform<MathLib::num_t>(DiscreteSineTransform2<MathLib::num_t>(), identitySequence);
    TestTransform<MathLib::num_t>(DiscreteSineTransform3<MathLib::num_t>(), identitySequence);
    TestTransform<MathLib::num_t>(DiscreteSineTransform4<MathLib::num_t>(), identitySequence);
}