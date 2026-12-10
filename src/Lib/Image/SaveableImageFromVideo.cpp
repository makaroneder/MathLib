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

#include "SaveableImageFromVideo.hpp"

namespace MathLib {
    SaveableImageFromVideo::SaveableImageFromVideo(void) : SaveableImage(), video(nullptr), frame(SIZE_MAX) {}
    SaveableImageFromVideo::SaveableImageFromVideo(size_t width, size_t height, SaveableVideo* video, size_t frame) : SaveableImage(width, height), video(video), frame(frame) {
        if (!(video && video->IsEmpty())) return;
        for (size_t i = 0; i < frame; i++)
            if (!video->Add(Frame(width, height, 0))) Panic("Failed to add frame to video");
        if (!video->Add(Frame(width, height, 1))) Panic("Failed to add frame to video");
    }
    SaveableImageFromVideo::~SaveableImageFromVideo(void) {
        if (video) delete video;
    }
    void SaveableImageFromVideo::SwitchFrame(size_t newFrame, bool saveFrame, bool loadFrame) {
        if (!video) return;
        if (saveFrame) video->At(frame).pixels = pixels;
        frame = newFrame;
        if (loadFrame) pixels = video->At(frame).pixels;
    }
    bool SaveableImageFromVideo::Save(Writable& file) const {
        if (!video) return false;
        video->At(frame).pixels = pixels;
        return video->Save(file);
    }
    bool SaveableImageFromVideo::Load(Readable& file) {
        if (!(video && video->Load(file))) return false;
        pixels = video->At(frame).pixels;
        return true;
    }
}