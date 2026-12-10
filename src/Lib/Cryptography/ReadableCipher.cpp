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

#include "ReadableCipher.hpp"
#include "../Interfaces/Sequence/ByteArray.hpp"

namespace MathLib {
    Array<uint8_t> ReadableCipher::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        ByteArray byteArray = ByteArray(data);
        return DecryptReadablePartial(byteArray, key, range);
    }
    Array<uint8_t> ReadableCipher::DecryptReadable(Readable& readable, const CipherKey& key) const {
        return DecryptReadablePartial(readable, key, Interval<size_t>(0, SIZE_MAX));
    }
}