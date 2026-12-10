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

#include "Animation.hpp"

namespace MathLib {
    Animation::Animation(void) : video(nullptr), timeLeft(0), frame(0) {}
    Animation::Animation(const Video* video) : video(video), timeLeft(video->AtUnsafe(0).duration), frame(0) {}
    bool Animation::IsEmpty(void) const {
        return !video || video->IsEmpty();
    }
    size_t Animation::GetWidth(void) const {
        return video ? video->GetWidth() : 0;
    }
    size_t Animation::GetHeight(void) const {
        return video ? video->GetHeight() : 0;
    }
    void Animation::Draw(Renderer& renderer, ssize_t centerX, ssize_t centerY) const {
        if (video) renderer.DrawImage(video->AtUnsafe(frame), centerX, centerY);
    }
    bool Animation::CopyTo(Renderer& renderer) const {
        return !video || renderer.CopyFromBuffer(video->AtUnsafe(frame));
    }
    void Animation::Reset(void) {
        frame = 0;
        if (video) timeLeft = video->AtUnsafe(0).duration;
    }
    bool Animation::Update(const num_t& value) {
        if (!video) return true;
        const size_t frames = video->GetSize();
        timeLeft -= value;
        bool ret = false;
        while (timeLeft <= 0) {
            const size_t tmp = frame;
            frame = (frame + 1) % frames;
            ret |= frame <= tmp;
            timeLeft += video->AtUnsafe(frame).duration;
        }
        return ret;
    }
    void Animation::Reverse(const num_t& value) {
        if (!video) return;
        const size_t frames = video->GetSize();
        timeLeft += value;
        while (true) {
            const num_t prev = video->AtUnsafe(frame).duration;
            if (timeLeft <= prev) break;
            timeLeft -= prev;
            frame = frame ? (frame - 1) % frames : frames - 1;
        }
    }
    bool Animation::Equals(const Animation& other) const {
        return (!video || other.video) && (video || !other.video) && frame == other.frame && timeLeft == other.timeLeft && (video == other.video || *video == *other.video);
    }
}