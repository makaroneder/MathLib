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

#include "XZCRC32Key.hpp"

namespace MathLib {
    const CipherKey xzCRC32Key = CipherKey(MakeArray<CipherKey>(
        CipherKey(ByteArray::ToByteArray<size_t>(32)),
        CipherKey(ByteArray::ToByteArray<CRC::Polynomial>(CRC::Polynomial::CRC32)),
        CipherKey(MakeArray<uint8_t>(true)),
        CipherKey(MakeArray<uint8_t>(true)),
        CipherKey(ByteArray::ToByteArray<uint64_t>(UINT32_MAX)),
        CipherKey(MakeArray<uint8_t>(true))
    ));
}