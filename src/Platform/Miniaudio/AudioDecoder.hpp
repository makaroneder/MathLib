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

#ifndef AudioDecoder_H
#define AudioDecoder_H
#include "AudioSource.hpp"
#include <miniaudio.h>
#include <stdint.h>

struct AudioDecoder : AudioSource {
    AudioDecoder(const char* inputPath, uint32_t channels, uint32_t sampleRate, bool loop);
    virtual ~AudioDecoder(void) override;
    [[nodiscard]] virtual size_t Read(void* output, size_t frameCount) override;

    private:
    ma_decoder decoder;
    uint32_t channels;
};

#endif