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

#include "GNUTAR.hpp"
#include "GNUTARHeader.hpp"
#include "../../../../Interfaces/Sequence/ByteArray.hpp"

namespace MathLib {
    FileCipherData GNUTAR::Identify(Readable& device, const CipherKey& key, size_t& unpaddedSize) const {
        if (!key.IsEmpty()) return FileCipherData();
        uint8_t buff[512];
        if (!device.ReadBuffer(buff, SizeOfArray(buff))) return FileCipherData();
        // TODO: Handle multi volume GNU archive
        const GNUTARHeader* header = (const GNUTARHeader*)buff;
        if (!header->IsValid()) return FileCipherData();
        unpaddedSize = header->GetSize();
        return FileCipherData(header->type == TARHeader::Type::Normal || header->type == TARHeader::Type::GNUNormal ? FileCipherData::Type::Normal : FileCipherData::Type::Skip, header->GetName(), GNUTARHeader::PaddSize(unpaddedSize));
    }
    Array<uint8_t> GNUTAR::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty()) return Array<uint8_t>();
        const size_t dataSize = data.GetSize();
        GNUTARHeader header;
        if (!header.Create(path, dataSize)) return Array<uint8_t>();
        size_t size = dataSize;
        const size_t rem = size % 512;
        if (rem) size += 512 - rem;
        ByteArray ret = ByteArray(size + sizeof(GNUTARHeader));
        if (!ret.Write<GNUTARHeader>(header)) return Array<uint8_t>();
        uint8_t buff[size];
        for (size_t i = 0; i < dataSize; i++) buff[i] = data.At(i);
        for (size_t i = dataSize; i < size; i++) buff[i] = 0;
        return ret.WriteBuffer(buff, size) ? ret.GetArray() : Array<uint8_t>();
    }
}