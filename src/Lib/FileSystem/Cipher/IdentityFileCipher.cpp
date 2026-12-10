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

#include "IdentityFileCipher.hpp"
#include "../../Interfaces/Sequence/ByteArray.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    FileCipherData IdentityFileCipher::Identify(Readable& device, const CipherKey& key) const {
        size_t unpaddedSize = 0;
        return Identify(device, key, unpaddedSize);
    }
    Array<uint8_t> IdentityFileCipher::DecryptReadablePartial(Readable& readable, const CipherKey& key, const Interval<size_t>& range) const {
        size_t unpaddedSize = 0;
        const FileCipherData header = Identify(readable, key, unpaddedSize);
        const size_t start = range.GetMin();
        const size_t end = Min<size_t>(range.GetMax(), unpaddedSize);
        if (start >= end || !readable.Skip(start)) return Array<uint8_t>();
        const size_t size = end - start;
        Array<uint8_t> ret = Array<uint8_t>(size);
        return readable.ReadBuffer(ret.GetValue(), size) ? ret : Array<uint8_t>();
    }
}