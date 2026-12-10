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

#include "EDE.hpp"
#include "../../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    EDE::EDE(Cipher& cipher) : cipher(cipher) {}
    Array<uint8_t> EDE::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        return key.type == CipherKey::Type::MultiKey && key.children.GetSize() == 3 ? cipher.Encrypt(cipher.Decrypt(cipher.Encrypt(data, key.children.AtUnsafe(0)), key.children.AtUnsafe(1)), key.children.AtUnsafe(2)) : Array<uint8_t>();
    }
    Array<uint8_t> EDE::DecryptPartial(const Sequence<uint8_t>& data, const CipherKey& key, const Interval<size_t>& range) const {
        return key.type == CipherKey::Type::MultiKey && key.children.GetSize() == 3 ? cipher.DecryptPartial(cipher.Encrypt(cipher.Decrypt(data, key.children.AtUnsafe(2)), key.children.AtUnsafe(1)), key.children.AtUnsafe(0), range) : Array<uint8_t>();
    }
}