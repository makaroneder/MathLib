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

#ifdef __x86_64__
#ifndef Multiboot_H
#define Multiboot_H
#include <Typedefs.hpp>

struct MultibootAPM {
    uint16_t version;
    uint16_t codeSegment;
    uint32_t offset;
    uint16_t codeSegment16;
    uint16_t dataSegment;
    uint16_t flags;
    uint16_t codeSegmentLength;
    uint16_t codeSegment16Length;
    uint16_t dataSegmentLength;

    [[nodiscard]] MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const;
};
struct MultibootFramebuffer {
    enum class Type : uint8_t {
        Indexed = 0,
        RGB,
        EGA,
        TypeCount,
    };
    static constexpr const char* typeStr[] = {
        "Indexed",
        "RGB",
        "EGA",
    };
    uint64_t address;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    uint8_t bitsPerPixel;
    Type type;

    [[nodiscard]] MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const;
} __attribute__((packed));
enum class MultibootMemoryMapEntryType : uint32_t {
    Available = 1,
    Reserved,
    ACPIReclaimable,
    NVS,
    BadRAM,
    TypeCount,
};
static constexpr const char* multibootMemoryMapEntryTypeStr[] = {
    "",
    "Available",
    "Reserved",
    "ACPI reclaimable",
    "NVS",
    "Bad RAM",
};

#endif
#endif