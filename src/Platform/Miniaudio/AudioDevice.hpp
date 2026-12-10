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

#ifndef AudioDevice_H
#define AudioDevice_H
#include "AudioSource.hpp"
#include <miniaudio.h>
#include <stdint.h>

struct AudioDevice : MathLib::Allocatable {
    AudioDevice(AudioSource& source, uint32_t channels, uint32_t sampleRate);
    virtual ~AudioDevice(void) override;
    [[nodiscard]] bool Play(void);

    private:
    static void DataCallback(ma_device* device, void* output, const void* input, uint32_t frameCount);
    ma_device device;
};

#endif