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

#ifndef MathLib_FileSystem_Cipher_FileCipher_H
#define MathLib_FileSystem_Cipher_FileCipher_H
#include "../../Cryptography/ReadableCipher.hpp"
#include "../../Interfaces/ByteDevice.hpp"
#include "FileCipherData.hpp"

namespace MathLib {
    struct FileCipher : ReadableCipher {
        MathLib::String path;

        [[nodiscard]] virtual bool IsValidHeader(Readable& device, const CipherKey& key) const = 0;
        [[nodiscard]] virtual bool IsValidFooter(Readable& device, const CipherKey& key) const = 0;
        [[nodiscard]] virtual bool Create(Writable& device, const CipherKey& key) const = 0;
        [[nodiscard]] virtual bool UpdateHeaderAndFooter(ByteDevice& device, const CipherKey& key) const = 0;
        [[nodiscard]] virtual FileCipherData Identify(Readable& device, const CipherKey& key) const = 0;
    };
}

#endif