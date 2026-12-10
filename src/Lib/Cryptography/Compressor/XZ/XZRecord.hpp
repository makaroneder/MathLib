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

#ifndef MathLib_Cryptography_Compressor_XZ_Record_H
#define MathLib_Cryptography_Compressor_XZ_Record_H
#include "../../../Interfaces/Saveable.hpp"
#include "../../ReadableCipher.hpp"
#include "XZFlags.hpp"

namespace MathLib {
    struct XZRecord;
    struct XZRecord : Saveable, ReadableCipher, Comparable<XZRecord> {
        size_t unpaddedSize;
        size_t uncompressedSize;

        XZRecord(void);
        XZRecord(size_t unpaddedSize, size_t uncompressedSize);
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] Array<uint8_t> Get(const Sequence<uint8_t>& data, XZFlags::CheckType checkType, uint8_t& paddingSize) const;
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;
        [[nodiscard]] virtual Array<uint8_t> DecryptReadablePartial(Readable& readable, const CipherKey& key, const Interval<size_t>& range) const override;
        [[nodiscard]] virtual bool Equals(const XZRecord& other) const override;
    };
}

#endif