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

#include "IdentityCipher.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    Array<uint8_t> IdentityCipher::Convert(const Sequence<uint8_t>& data, const CipherKey& key, size_t limit) const {
        const size_t end = Min<size_t>(data.GetSize(), limit);
        return key.IsEmpty() ? CollectionToArray(SubSequence<uint8_t>(data, Interval<size_t>(0, end))) : Array<uint8_t>();
    }
}