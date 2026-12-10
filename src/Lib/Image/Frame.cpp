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

#include "Frame.hpp"

namespace MathLib {
    Frame::Frame(void) : Image(), duration() {}
    Frame::Frame(size_t width, size_t height, const num_t& duration) : Image(width, height), duration(duration) {}
    Frame::Frame(const Image& image, const num_t& duration) : Image(image), duration(duration) {}
    bool Frame::IsValid(void) const {
        return duration >= 0;
    }
    bool Frame::operator==(const Frame& other) const {
        return FloatsEqual<num_t>(duration, other.duration) && Image::operator==(other);
    }
    bool Frame::operator!=(const Frame& other) const {
        return !(*this == other);
    }
}