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

#include "CipherKey.hpp"

namespace MathLib {
    CipherKey::CipherKey(void) : data(), children(), type(Type::Normal) {}
    CipherKey::CipherKey(const Sequence<uint8_t>& data) : data(data), children(), type(Type::Normal) {}
    CipherKey::CipherKey(ByteArray& data) : data(data), children(), type(Type::Normal) {}
    CipherKey::CipherKey(const Sequence<CipherKey>& children) : data(), children(CollectionToArray<CipherKey>(children)), type(Type::MultiKey) {}
    String CipherKey::ToString(const Sequence<char>& padding) const {
        const String padd = CollectionToString(padding);
        const String padd2 = padd + '\t';
        MathLib::String ret = "{\n";
        switch (type) {
            case Type::Normal: {
                ret += DumpMemory<uint8_t>(data, 16, false, padd2) + '\n';
                break;
            }
            case Type::MultiKey: {
                for (const CipherKey& child : children) ret += padd2 + child.ToString(padd2) + '\n';
                break;
            }
            default: return "";
        }
        return ret + padd + '}';
    }
    bool CipherKey::IsEmpty(void) const {
        switch (type) {
            case Type::Normal: return data.IsEmpty();
            case Type::MultiKey: return children.IsEmpty();
            default: return false;
        }
    }
    bool CipherKey::CheckDataSize(size_t size) const {
        return type == Type::Normal && data.GetSize() == size;
    }
    bool CipherKey::CheckChildrenSize(size_t size) const {
        return type == Type::MultiKey && children.GetSize() == size;
    }
    bool CipherKey::Equals(const CipherKey& other) const {
        return type == other.type && data == other.data && children == other.children;
    }
}