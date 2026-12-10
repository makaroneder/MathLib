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

#ifndef MathLib_Cryptography_Compressor_XZ_Filter_H
#define MathLib_Cryptography_Compressor_XZ_Filter_H
#include "../../Cipher.hpp"
#include "../../../Interfaces/Saveable.hpp"

namespace MathLib {
    struct XZFilter;
    struct XZFilter : Cipher, Saveable, Comparable<XZFilter> {
        enum class Type : size_t {
            Delta = 0x03,
            BranchCallJumpX86,
            BranchCallJumpPowerPC,
            BranchCallJumpIA64,
            BranchCallJumpArm,
            BranchCallJumpArmThumb,
            BranchCallJumpSPARC,
            BranchCallJumpARM64,
            BranchCallJumpRISCV,
            LZMA2 = 0x21,
        };
        Array<uint8_t> key;
        Type id;

        XZFilter(void);
        XZFilter(Type id, const Array<uint8_t>& key);
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;
        [[nodiscard]] virtual Array<uint8_t> DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const override;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual bool Equals(const XZFilter& other) const override;
    };
}

#endif