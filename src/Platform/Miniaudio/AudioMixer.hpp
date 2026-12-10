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

#ifndef AudioMixer_H
#define AudioMixer_H
#include "AudioSource.hpp"
#include <Typedefs.hpp>

struct AudioMixer : AudioSource {
    AudioMixer(uint32_t channels);
    virtual ~AudioMixer(void) override;
    [[nodiscard]] bool Add(AudioSource* source);
    [[nodiscard]] virtual size_t Read(void* output, size_t frameCount) override;

    private:
    MathLib::Array<AudioSource*> sources;
    uint32_t channels;
};

#endif