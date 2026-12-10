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

#ifndef MathLib_Cryptography_Channel_FlipChannel_H
#define MathLib_Cryptography_Channel_FlipChannel_H
#include "../Cipher.hpp"
#include "../../Bitmap.hpp"
#include "../../Interfaces/Sequence/IdentitySequence.hpp"

namespace MathLib {
    template <typename Number, typename Measure>
    struct FlipChannel : OneWayCipher {
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override {
            if (!key.IsEmpty()) return Array<uint8_t>();
            Bitmap ret = Bitmap(data);
            const Measure measure = Measure(IdentitySequence<Number>(ret.GetSize()));
            for (size_t i = 0; i < ret.GetSize(); i++)
                if (RandomFloat() <= measure.MassFunction(i) && !ret.Flip(i)) return Array<uint8_t>();
            return CollectionToArray<uint8_t>(ret.GetArray());
        }
    };
}

#endif