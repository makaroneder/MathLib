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

#include <Interfaces/Sequence/VariadicSequence.hpp>
#include <Cryptography/Code/RepetitionCode.hpp>
#include <Cryptography/Cipher/NestedCipher.hpp>
#include <Cryptography/Channel/FlipChannel.hpp>
#include <Cryptography/Channel/Channel.hpp>
#include <Math/UniformDiscreteMeasure.hpp>
#include <Cryptography/Cipher/ROT13.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem&) {
    #ifndef Debug
    srand(time(nullptr));
    #endif
    MathLib::FlipChannel<MathLib::num_t, MathLib::UniformDiscreteMeasure<MathLib::num_t>> flip;
    MathLib::NestedCipher cipher = MathLib::NestedCipher(MathLib::MakeArray<MathLib::Cipher*>(
        new MathLib::RepetitionCode(),
        new MathLib::ROT13()
    ));
    const MathLib::Channel channel = MathLib::Channel(
        flip, cipher
    );
    const MathLib::String message = "Hello";
    const MathLib::String tmp = channel.SendString(message,
        MathLib::CipherKey(MathLib::MakeArray<MathLib::CipherKey>(
            MathLib::CipherKey(),
            MathLib::CipherKey(MathLib::MakeArray<MathLib::CipherKey>(
                MathLib::CipherKey(MathLib::ByteArray::ToByteArray<uint64_t>(MathLib::VariadicSequence<uint64_t, 3>())),
                MathLib::CipherKey()
            ))
        ))
    );
    std::cout << "Sent: " << message << std::endl;
    std::cout << "Recieved: " << tmp << std::endl;
    const size_t diff = message.GetSize() - tmp.GetSize();
    std::cout << "Lost data: " << diff << std::endl;
    if (!diff) std::cout << "Hamming distance: " << message.GetHammingDistance(tmp) << std::endl;
}