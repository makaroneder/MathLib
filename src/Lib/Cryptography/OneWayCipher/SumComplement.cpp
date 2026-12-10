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

#include "SumComplement.hpp"
#include "../../Bitmap.hpp"

namespace MathLib {
    Array<uint8_t> SumComplement::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (key.type != CipherKey::Type::Normal || key.data.GetSize() != sizeof(uint64_t)) return Array<uint8_t>();
        const uint64_t bits = key.data.AsT<uint64_t>().Get();
        Bitmap ret = Bitmap(bits);
        ret.Fill(false);
        Bitmap mask = ret;
        mask.Fill(true);
        const Bitmap input = Bitmap(data);
        const size_t size = input.GetSize();
        for (size_t i = 0; i < size; i += bits) {
            bool overflow = false;
            for (size_t j = 0; j < bits; j++) {
                const bool tmp = ret.At(j);
                if (tmp == input.At(i + j)) {
                    if (!ret.Set(j, overflow)) return Array<uint8_t>();
                    overflow = tmp;
                }
                else if (!ret.Set(j, !overflow)) return Array<uint8_t>();
            }
            ret &= mask;
        }
        return (~ret).GetArray();
    }
}