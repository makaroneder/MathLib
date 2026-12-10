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

#include "AudioDevice.hpp"
#include <Typedefs.hpp>

AudioDevice::AudioDevice(AudioSource& source, uint32_t channels, uint32_t sampleRate) {
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;
    config.playback.channels = channels;
    config.sampleRate = sampleRate;
    config.dataCallback = &DataCallback;
    config.pUserData = &source;
    if (ma_device_init(nullptr, &config, &device) != MA_SUCCESS) MathLib::Panic("Failed to init audio device");
}
AudioDevice::~AudioDevice(void) {
    ma_device_uninit(&device);
}
bool AudioDevice::Play(void) {
    return ma_device_start(&device) == MA_SUCCESS;
}
void AudioDevice::DataCallback(ma_device* device, void* output, const void* input, uint32_t frameCount) {
    (void)input;
    MathLib::MemorySet32(output, frameCount * device->playback.channels, 0);
    (void)((AudioSource*)device->pUserData)->Read(output, frameCount);
}