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

#ifndef MathLib_Image_TGA_ExtensionArea_H
#define MathLib_Image_TGA_ExtensionArea_H
#include "../../Interfaces/Sequence/Sequence.hpp"

namespace MathLib {
    struct TGAExtensionArea {
        uint16_t extensionSize;
        char authorName[41];
        char authorComments[324];
        uint16_t timestamp[6];
        char jobName[41];
        uint16_t jobTime[3];
        char softwareID[41];
        uint16_t softwareVersion;
        uint32_t keyColor;
        uint16_t pixelAspectRatio[2];
        uint16_t gammaValue[2];
        uint32_t colorCorrectionOffset;
        uint32_t postageStampOffset;
        uint32_t scanLineOffset;
        uint8_t attributesType;

        TGAExtensionArea(void);
        TGAExtensionArea(const Sequence<char>& authorName, const Sequence<char>& jobName, const Sequence<char>& softwareID, const Sequence<char>& authorComments1, const Sequence<char>& authorComments2, const Sequence<char>& authorComments3, const Sequence<char>& authorComments4, uint8_t attributesType);
    } __attribute__((packed));
}

#endif