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

#ifndef GitBlob_H
#define GitBlob_H
#include <Cryptography/ReadableCipher.hpp>

struct GitBlob : MathLib::ReadableCipher {
    static constexpr const char* blobStart = "blob ";

    [[nodiscard]] virtual MathLib::Array<uint8_t> Encrypt(const MathLib::Sequence<uint8_t>& data, const MathLib::CipherKey& key) const override;
    [[nodiscard]] virtual MathLib::Array<uint8_t> DecryptReadablePartial(MathLib::Readable& readable, const MathLib::CipherKey& key, const MathLib::Interval<size_t>& range) const override;
};

#endif