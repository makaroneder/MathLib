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

#ifndef MathLib_Executable_ELF_Symbol_H
#define MathLib_Executable_ELF_Symbol_H
#include "../../Interfaces/Formatter.hpp"

namespace MathLib {
    struct ELFSymbol {
        enum class Type : uint8_t {
            None = 0x00,
            Data,
            Code,
            Section,
            FileName,
            Common,
            ThreadLocal,
            OSSpecificStart = 0x0a,
            GNUIndirectCode = OSSpecificStart,
            OSSpecificEnd = 0x0c,
            CPUSpecificStart,
            CPUSpecificEnd = 0x0f,
        };
        enum class Bind : uint8_t {
            Local = 0x00,
            Global,
            Weak,
            OSSpecificStart = 0x0a,
            GNUUnique = OSSpecificStart,
            OSSpecificEnd = 0x0c,
            CPUSpecificStart,
            CPUSpecificEnd = 0x0f,
        };
        enum class Visibility : uint8_t {
            Default = 0x00,
            CPUSpecific,
            Hidden,
            Protected,
        };
        uint32_t name;
        uint8_t type : 4;
        uint8_t bind : 4;
        uint8_t visibility : 2;
        uint8_t reserved : 6;
        uint16_t section;
        uint64_t value;
        uint64_t size;

        [[nodiscard]] bool operator==(const ELFSymbol& other) const;
        [[nodiscard]] bool operator!=(const ELFSymbol& other) const;
    } __attribute__((packed));
    MakeFormatter(ELFSymbol, self, padding, {
        // TODO: Convert type, bind and visibility to string
        const String padd = CollectionToString(padding);
        return "{\n"_M +
            padd + "\tName: 0x" + MathLib::ToString(self.name, 16) + '\n' +
            padd + "\tType: 0x" + MathLib::ToString(self.type, 16) + '\n' +
            padd + "\tBind: 0x" + MathLib::ToString(self.bind, 16) + '\n' +
            padd + "\tVisibility: 0x" + MathLib::ToString(self.visibility, 16) + '\n' +
            padd + "\tReserved: 0x" + MathLib::ToString(self.reserved, 16) + '\n' +
            padd + "\tSection: 0x" + MathLib::ToString(self.section, 16) + '\n' +
            padd + "\tValue: 0x" + MathLib::ToString(self.value, 16) + '\n' +
            padd + "\tSize: " + MathLib::ToString(self.size, 10) + '\n' +
        padd + '}';
    });
}

#endif