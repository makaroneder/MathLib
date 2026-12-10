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

#ifndef MathLib_Cryptography_Compressor_Deflate_H
#define MathLib_Cryptography_Compressor_Deflate_H
#include "../ReadableCipher.hpp"
#include "../../Bitmap.hpp"
#include "DeflateTree.hpp"

namespace MathLib {
    struct Deflate : ReadableCipher {
        Deflate(void);
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;
        [[nodiscard]] virtual Array<uint8_t> DecryptReadablePartial(Readable& readable, const CipherKey& key, const Interval<size_t>& range) const override;

        private:
        void GenerateTree(DeflateTree& tree, const uint8_t* lengths, uint16_t size) const;
        [[nodiscard]] uint16_t Decode(const DeflateTree& tree, Readable& readable, Bitmap& bitmap, size_t& i) const;
        [[nodiscard]] uint64_t Read(Readable& readable, Bitmap& bitmap, size_t& i, uint8_t bits) const;
        DeflateTree fixedDataTree;
        DeflateTree fixedDistTree;
    };
}

#endif