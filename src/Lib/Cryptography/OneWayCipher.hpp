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

#ifndef MathLib_Cryptography_OneWayCipher_H
#define MathLib_Cryptography_OneWayCipher_H
#include "../Interfaces/Sequence/ExternArray.hpp"
#include "CipherKey.hpp"

namespace MathLib {
    struct OneWayCipher : Allocatable {
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const = 0;
        [[nodiscard]] bool EncryptWritable(Writable& writable, const Sequence<uint8_t>& data, const CipherKey& key) const;
        template <typename T>
        [[nodiscard]] Array<uint8_t> EncryptT(const Sequence<T>& data, const CipherKey& key) const {
            const size_t size = data.GetSize();
            T tmp[size];
            for (size_t i = 0; i < size; i++) tmp[i] = data.AtUnsafe(i);
            const ExternArray<uint8_t> seq = ExternArray<uint8_t>((uint8_t*)tmp, size * sizeof(T));
            return Encrypt(seq, key);
        }
        template <typename T>
        [[nodiscard]] bool IsEncrypted(const Sequence<T>& data, const Sequence<uint8_t>& encrypted, const CipherKey& key) const {
            return EncryptT<T>(data, key) == encrypted;
        }
    };
}

#endif