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

#include "../../Interfaces/Sequence/ExternArray.hpp"
#include "../../Cryptography/Compressor/ZLib.hpp"
#include "../../Physics/SIUnits.hpp"
#include "AsepriteImageCelChunk.hpp"
#include "AsepriteChunkHeader.hpp"
#include "AsepriteFrameHeader.hpp"
#include "AsepriteLayerChunk.hpp"
#include "AsepriteHeader.hpp"
#include "../../Bitmap.hpp"
#include "../../Memory.hpp"
#include "../../Color.hpp"
#include "Aseprite.hpp"

namespace MathLib {
    bool Aseprite::Save(Writable& file) const {
        AsepriteHeader header;
        header.frames = GetSize();
        header.width = GetWidth();
        header.height = GetHeight();
        header.bpp = 32;
        header.flags = 1 << (uint8_t)AsepriteHeader::Flag::HasOpacityLayer;
        const AsepriteLayerChunk layer = AsepriteLayerChunk(header.width, header.height);
        const AsepriteImageCelChunk celChunk = AsepriteImageCelChunk(header.width, header.height, true);
        AsepriteFrameHeader frame;
        frame.size = sizeof(AsepriteFrameHeader) + layer.size + celChunk.size;
        frame.chunks16 = 2;
        header.size = sizeof(AsepriteHeader) + header.frames * frame.size;
        if (!file.Write<AsepriteHeader>(header)) return false;
        for (uint32_t i = 0; i < header.frames; i++) {
            frame.duration = Millisecond<num_t>(Second<num_t>(frames.AtUnsafe(i).duration)).GetValue();
            if (!file.Write<AsepriteFrameHeader>(frame) || !file.Write<AsepriteLayerChunk>(layer) || !file.Write<AsepriteImageCelChunk>(celChunk)) return false;
            for (uint32_t y = 0; y < header.height; y++) {
                for (uint32_t x = 0; x < header.width; x++) {
                    const Color pixel = frames.AtUnsafe(i).pixels.AtUnsafe(x, y);
                    if (!file.Write<uint8_t>(pixel.rgba.r) || !file.Write<uint8_t>(pixel.rgba.g) || !file.Write<uint8_t>(pixel.rgba.b) || !file.Write<uint8_t>(pixel.rgba.a)) return false;
                }
            }
        }
        return true;
    }
    bool Aseprite::Load(Readable& file) {
        AsepriteHeader header;
        if (!file.Read<AsepriteHeader>(header) || !header.IsValid() || header.bpp != 32) return false;
        frames = Array<Frame>(header.frames);
        for (uint32_t i = 0; i < header.frames; i++) {
            AsepriteFrameHeader frame;
            if (!file.Read<AsepriteFrameHeader>(frame) || !frame.IsValid()) return false;
            const uint32_t chunks = frame.chunks16 == UINT16_MAX && frame.chunks32 ? frame.chunks32 : frame.chunks16;
            for (uint64_t j = 0; j < chunks; j++) {
                uint32_t size = 0;
                if (!file.Read<uint32_t>(size) || size < sizeof(AsepriteChunkHeader)) return false;
                uint8_t buff[size];
                MemoryCopy(&size, buff, sizeof(uint32_t));
                if (!file.ReadBuffer(buff + sizeof(uint32_t), size - sizeof(uint32_t))) return false;
                const AsepriteChunkHeader* chunk = (const AsepriteChunkHeader*)buff;
                switch (chunk->type) {
                    case AsepriteChunkHeader::Type::Cel: {
                        const AsepriteCelChunk* cel = (const AsepriteCelChunk*)chunk;
                        if (cel->type != AsepriteCelChunk::Type::Raw && cel->type != AsepriteCelChunk::Type::CompressedImage) break;
                        const AsepriteImageCelChunk* img = (const AsepriteImageCelChunk*)cel;
                        frames.AtUnsafe(i) = Frame(header.width, header.height, Millisecond<num_t>(frame.duration > 0 ? frame.duration : header.speed).ToBaseUnit().GetValue());
                        const ssize_t maxX = Min<ssize_t>(header.width - img->x, img->width);
                        const ssize_t maxY = Min<ssize_t>(header.height - img->y, img->height);
                        const size_t minX = Max<ssize_t>(-img->x, 0);
                        const size_t minY = Max<ssize_t>(-img->y, 0);
                        if (cel->type == AsepriteCelChunk::Type::CompressedImage) {
                            const Array<uint32_t> pixels = ZLib().DecryptT<uint32_t>(Array<uint8_t>((const uint8_t*)img->pixels, img->size - sizeof(AsepriteCelChunk)), CipherKey(MakeArray<uint8_t>(true)));
                            for (ssize_t y = minY; y < maxY; y++) {
                                for (ssize_t x = minX; x < maxX; x++) {
                                    const uint32_t pixel = pixels.AtUnsafe(y * img->width + x);
                                    const uint8_t* tmp = (const uint8_t*)&pixel;
                                    frames.AtUnsafe(i).pixels.AtUnsafe(x + img->x, y + img->y) = Color(tmp[0], tmp[1], tmp[2], tmp[3]).hex;
                                }
                            }
                        }
                        else for (ssize_t y = minY; y < maxY; y++) {
                            for (ssize_t x = minX; x < maxX; x++) {
                                const uint8_t* tmp = (const uint8_t*)&img->pixels[y * img->width + x];
                                frames.AtUnsafe(i).pixels.AtUnsafe(x + img->x, y + img->y) = Color(tmp[0], tmp[1], tmp[2], tmp[3]).hex;
                            }
                        }
                        break;
                    }
                    default: break;
                }
            }
        }
        return true;
    }
}