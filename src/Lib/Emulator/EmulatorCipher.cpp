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

#include "EmulatorCipher.hpp"

namespace MathLib {
    EmulatorCipher::EmulatorCipher(Emulator& emulator) : Emulator(), emulator(emulator) {}
    bool EmulatorCipher::Reset(void) {
        return true;
    }
    bool EmulatorCipher::Run(void) {
        return emulator.Reset() && emulator.Run();
    }
    Array<uint8_t> EmulatorCipher::Encrypt(const Sequence<uint8_t>& data, const CipherKey& key) const {
        if (!key.IsEmpty() || !emulator.Reset()) return Array<uint8_t>();
        emulator.memory = CollectionToArray<uint8_t>(data);
        return emulator.Run() ? emulator.memory : Array<uint8_t>();
    }
}