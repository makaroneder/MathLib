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

#ifndef MathLib_MAC_H
#define MathLib_MAC_H
#include "Interfaces/Saveable.hpp"

namespace MathLib {
    struct MAC : Collection<uint8_t>, Saveable, Printable {
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual bool Add(const uint8_t& value) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual uint8_t* GetValue(void) override;
        [[nodiscard]] virtual const uint8_t* GetValue(void) const override;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;

        private:
        union {
            struct {
                bool multicast : 1;
                bool locallyAdministered : 1;
                uint8_t organisationallyUniqueIdentifier0 : 6;
                uint8_t organisationallyUniqueIdentifier[2];
                uint8_t networkInterfaceControllerSpecific[3];
            } __attribute__((packed));
            uint8_t buffer[6];
        };
    };
}

#endif