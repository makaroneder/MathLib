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

#ifndef MathLib_Cryptography_Compressor_BytePairEncoding_H
#define MathLib_Cryptography_Compressor_BytePairEncoding_H
#include "BytePairEncodingGrammar.hpp"
#include "../../ReadableCipher.hpp"

namespace MathLib {
    struct BytePairEncoding : ReadableCipher {
        [[nodiscard]] static BytePairEncodingGrammar GenerateGrammar(const Sequence<uint8_t>& data);
        [[nodiscard]] virtual Array<uint8_t> Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const override;
        [[nodiscard]] virtual Array<uint8_t> DecryptReadablePartial(Readable& readable, const CipherKey& key, const Interval<size_t>& range) const override;
        
        private:
        [[nodiscard]] Array<uint8_t> DecryptSingle(size_t name, const Sequence<BytePairEncodingSubstitute>& substitutes) const;
    };
}

#endif