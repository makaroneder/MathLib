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

#include "../../Interfaces/Sequence/TransformSequence.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"
#include "../../Interfaces/FunctionT.hpp"
#include "Channel.hpp"

namespace MathLib {
    Channel::Channel(OneWayCipher& channel, Cipher& cipher) : channel(channel), cipher(cipher) {}
    Array<uint8_t> Channel::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (key.type != CipherKey::Type::MultiKey || key.children.GetSize() != 2) return Array<uint8_t>();
        return cipher.Decrypt(channel.Encrypt(cipher.Encrypt(data, key.children.AtUnsafe(1)), key.children.AtUnsafe(0)), key.children.AtUnsafe(1));
    }
    String Channel::SendString(const Sequence<char>& data, const CipherKey& key) const {
        return CollectionToString(TransformSequence<char, uint8_t>(EncryptT<char>(data, key), MakeFunctionT<char, uint8_t>([](uint8_t ret) -> char {
            return ret;
        })));
    }
}