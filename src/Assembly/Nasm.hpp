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

#ifndef Nasm_H
#define Nasm_H
#include "AssemblyOutput.hpp"

struct Nasm : AssemblyOutput {
    enum class Mode : uint8_t {
        Real16,
        Protected32,
        Long64,
    };
    Nasm(Mode mode);
    [[nodiscard]] virtual bool Encode(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const override;

    private:
    Mode mode;

    [[nodiscard]] uint8_t GetPointerSize(void) const;
    [[nodiscard]] bool WriteString(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const;
    [[nodiscard]] bool WriteIdentifier(const MathLib::ParserNode& node, MathLib::ByteDevice& output) const;
    [[nodiscard]] bool EncodeValue(const MathLib::ParserNode& node, MathLib::ByteDevice& output, uint8_t bits) const;
    [[nodiscard]] bool EncodeInternal(const MathLib::ParserNode& node, MathLib::ByteDevice& output, const MathLib::String& padding) const;
};

#endif