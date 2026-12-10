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

#include "AudioMixer.hpp"

AudioMixer::AudioMixer(uint32_t channels) : sources(), channels(channels) {}
AudioMixer::~AudioMixer(void) {
    for (AudioSource*& source : sources) delete source;
}
bool AudioMixer::Add(AudioSource* source) {
    return source && sources.Add(source);
}
size_t AudioMixer::Read(void* output, size_t frameCount) {
    if (sources.GetSize() == 0) return 0;
    if (sources.GetSize() == 1) return sources.AtUnsafe(0)->Read(output, frameCount);
    float* const output32 = (float*)output;
    float* const buffer = new float[frameCount * channels];
    size_t maxSize = 0;
    for (AudioSource*& source : sources) {
        const size_t size = source->Read(buffer, frameCount) * channels;
        for (size_t i = 0; i < size; i++) output32[i] += buffer[i];
        if (maxSize < size) maxSize = size;
    }
    delete [] buffer;
    return maxSize / channels;
}