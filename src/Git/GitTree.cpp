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

#include "GitTree.hpp"
#include <Cryptography/OneWayCipher/SHA/SHA1.hpp>
#include <Interfaces/Sequence/ExternArray.hpp>
#include <Cryptography/Compressor/ZLib.hpp>

MathLib::String GitTree::GetHash(void) const {
    const MathLib::Array<uint8_t> hash = MathLib::SHA1().Encrypt(SaveInternal(), MathLib::CipherKey());
    const size_t size = hash.GetSize();
    MathLib::String ret;
    for (size_t i = 0; i < size; i++) ret += MathLib::ToString(hash.AtUnsafe(i), 16, 2);
    return ret;
}
MathLib::ByteArray GitTree::SaveInternal(void) const {
    const size_t elementCount = elements.GetSize();
    size_t size = elementCount * (7 + 1 + 20);
    for (const MathLib::DictionaryElement<MathLib::String, MathLib::String>& element : elements)
        size += element.GetKey().GetSize();
    const MathLib::String sizeStr = MathLib::ToString(size, 10);
    MathLib::ByteArray buffer = MathLib::ByteArray(5 + sizeStr.GetSize() + 1 + size);
    if (!buffer.Puts(treeStart)) return MathLib::Array<uint8_t>();
    if (!buffer.Puts(sizeStr) || !buffer.Write<char>('\0')) return MathLib::Array<uint8_t>();
    for (const MathLib::DictionaryElement<MathLib::String, MathLib::String>& element : elements) {
        if (!buffer.WriteBuffer(fileMode, 7) || !buffer.Puts(element.GetKey()) || !buffer.Write<char>('\0')) return MathLib::Array<uint8_t>();
        const size_t size = element.value.GetSize();
        for (size_t i = 0; i < size; i += 2)
            if (!buffer.Write<uint8_t>(MathLib::StringToU8(element.value.AtUnsafe(i), element.value.AtUnsafe(i + 1)))) return MathLib::Array<uint8_t>();
    }
    return buffer;
}
bool GitTree::Save(MathLib::Writable& file) const {
    const MathLib::Array<uint8_t> data = MathLib::ZLib().Encrypt(SaveInternal(), MathLib::CipherKey());
    return file.WriteCollection<uint8_t>(data);
}
bool GitTree::Load(MathLib::Readable& file) {
    const MathLib::Array<uint8_t> data = MathLib::ZLib().DecryptReadable(file, MathLib::CipherKey());
    size_t i = 5;
    if (!data.StartsWith(MathLib::ExternArray<uint8_t>((uint8_t*)treeStart, i))) return false;
    const size_t size = data.GetSize();
    MathLib::String sizeStr;
    while (true) {
        if (i >= size) return false;
        const char tmp = data.AtUnsafe(i++);
        if (!tmp) break;
        sizeStr += tmp;
    }
    if (MathLib::ToString(size - i, 10) != sizeStr) return false;
    while (i < size) {
        while (true) {
            const char tmp = data.AtUnsafe(i++);
            if (tmp == ' ') break;
        }
        MathLib::String name;
        while (true) {
            const char tmp = data.AtUnsafe(i++);
            if (!tmp) break;
            name += tmp;
        }
        MathLib::String hash;
        for (uint8_t j = 0; j < 20; j++) hash += MathLib::ToString(data.AtUnsafe(i++), 16, 2);
        if (!elements.Add(name, hash)) return false;
    }
    return true;
}
MathLib::String GitTree::ToString(const MathLib::Sequence<char>& padding) const {
    const MathLib::String padd = MathLib::CollectionToString(padding);
    const MathLib::String padd2 = padd + '\t';
    MathLib::String ret = "{\n";
    for (const MathLib::DictionaryElement<MathLib::String, MathLib::String>& element : elements)
        ret += element.ToString(padd2);
    return ret + padd + '}';
}