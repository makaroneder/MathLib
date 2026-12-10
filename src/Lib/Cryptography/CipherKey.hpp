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

#ifndef MathLib_Cryptography_CipherKey_H
#define MathLib_Cryptography_CipherKey_H
#include "../Interfaces/Sequence/ByteArray.hpp"

namespace MathLib {
    struct CipherKey;
    struct CipherKey : Comparable<CipherKey>, Printable {
        enum class Type : uint8_t {
            Normal,
            MultiKey,
        };
        ByteArray data;
        Array<CipherKey> children;
        Type type;

        CipherKey(void);
        CipherKey(const Sequence<uint8_t>& data);
        CipherKey(ByteArray& data);
        CipherKey(const Sequence<CipherKey>& children);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool IsEmpty(void) const;
        [[nodiscard]] bool CheckDataSize(size_t size) const;
        [[nodiscard]] bool CheckChildrenSize(size_t size) const;
        [[nodiscard]] virtual bool Equals(const CipherKey& other) const override;
    };
}

#endif