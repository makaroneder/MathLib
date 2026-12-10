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

#include "GitBlob.hpp"

MathLib::Array<uint8_t> GitBlob::Encrypt(const MathLib::Sequence<uint8_t>& data, const MathLib::CipherKey& key) const {
    if (!key.IsEmpty()) return MathLib::Array<uint8_t>();
    const size_t size = data.GetSize();
    const MathLib::String str = MathLib::String(blobStart) + MathLib::ToString(size, 10);
    MathLib::Array<uint8_t> ret = MathLib::Array<uint8_t>((const uint8_t*)str.GetValue(), str.GetSize() + 1);
    if (!ret.AddSequence(data)) return MathLib::Array<uint8_t>();
    return ret;
}
MathLib::Array<uint8_t> GitBlob::DecryptReadablePartial(MathLib::Readable& readable, const MathLib::CipherKey& key, const MathLib::Interval<size_t>& range) const {
    if (!key.IsEmpty()) return MathLib::Array<uint8_t>();
    char startStr[6];
    if (!readable.ReadBuffer(startStr, SizeOfArray(startStr) - 1)) return MathLib::Array<uint8_t>();
    startStr[5] = '\0';
    if (MathLib::String(blobStart) != startStr) return MathLib::Array<uint8_t>();
    MathLib::String sizeStr;
    while (true) {
        char tmp;
        if (!readable.Read<char>(tmp)) return MathLib::Array<uint8_t>();
        if (!tmp) break;
        sizeStr += tmp;
    }
    const size_t size = MathLib::StringToNumber(sizeStr);
    const size_t start = range.GetMin();
    const size_t end = MathLib::Min<size_t>(range.GetMax(), size);
    if (end <= start || !readable.Skip(start)) return MathLib::Array<uint8_t>();
    const size_t readSize = end - start;
    MathLib::Array<uint8_t> ret = MathLib::Array<uint8_t>(readSize);
    if (!readable.ReadBuffer(ret.GetValue(), readSize)) return MathLib::Array<uint8_t>();
    return ret;
}