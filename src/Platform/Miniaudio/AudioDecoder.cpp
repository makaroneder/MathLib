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

#include "AudioDecoder.hpp"
#include <Typedefs.hpp>

AudioDecoder::AudioDecoder(const char* inputPath, uint32_t channels, uint32_t sampleRate, bool loop) : channels(channels) {
    const ma_decoder_config config = ma_decoder_config_init(ma_format_f32, channels, sampleRate);
    if (ma_decoder_init_file(inputPath, &config, &decoder) != MA_SUCCESS) MathLib::Panic("Failed to init audio decoder");
    if (ma_data_source_set_looping(&decoder, loop) != MA_SUCCESS) MathLib::Panic("Failed to set looping mode of audio decoder");
}
AudioDecoder::~AudioDecoder(void) {
    if (ma_decoder_uninit(&decoder) != MA_SUCCESS) MathLib::Panic("Failed to delete audio decoder");
}
size_t AudioDecoder::Read(void* output, size_t frameCount) {
    ma_uint64 read = 0;
    return ma_data_source_read_pcm_frames(&decoder, output, frameCount, &read) == MA_SUCCESS ? read : 0;
}