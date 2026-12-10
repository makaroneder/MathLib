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

#ifndef MathLib_FileSystem_Cipher_Ar_H
#define MathLib_FileSystem_Cipher_Ar_H
#include "../IdentityFileCipher.hpp"

namespace MathLib {
    struct Ar : IdentityFileCipher {
        static constexpr const char* signature1 = "!<arch>\n";
        static constexpr const char* signature2 = "!<thin>\n";

        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;
        [[nodiscard]] virtual bool IsValidHeader(Readable& readable, const CipherKey& key) const override;
        [[nodiscard]] virtual bool IsValidFooter(Readable& readable, const CipherKey& key) const override;
        [[nodiscard]] virtual bool Create(Writable& writable, const CipherKey& key) const override;
        [[nodiscard]] virtual bool UpdateHeaderAndFooter(ByteDevice& device, const CipherKey& key) const override;
        [[nodiscard]] virtual FileCipherData Identify(Readable& readable, const CipherKey& key, size_t& unpaddedSize) const override;
    };
}

#endif