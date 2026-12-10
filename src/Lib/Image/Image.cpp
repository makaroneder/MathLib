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

#include "Image.hpp"

namespace MathLib {
    Image::Image(void) : pixels() {}
    Image::Image(size_t width, size_t height) : pixels(Matrix<uint32_t>(width, height)) {}
    size_t Image::GetWidth(void) const {
        return pixels.GetWidth();
    }
    size_t Image::GetHeight(void) const {
        return pixels.GetHeight();
    }
    size_t Image::GetSize(void) const {
        return pixels.GetWidth() * pixels.GetHeight();
    }
    template <> void Image::FillBytes(uint8_t value) {
        pixels.FillBytes8(value);
    }
    template <> void Image::FillBytes(uint16_t value) {
        pixels.FillBytes16(value);
    }
    template <> void Image::FillBytes(uint32_t value) {
        pixels.FillBytes32(value);
    }
    template <> void Image::FillBytes(uint64_t value) {
        pixels.FillBytes64(value);
    }
    void Image::Fill(uint32_t color) {
        pixels.FillBytes32(color);
    }
    uint32_t& Image::AtUnsafe(size_t x, size_t y) {
        return pixels.AtUnsafe(x, y);
    }
    uint32_t Image::AtUnsafe(size_t x, size_t y) const {
        return pixels.AtUnsafe(x, y);
    }
    uint32_t& Image::At(size_t x, size_t y) {
        return pixels.At(x, y);
    }
    uint32_t Image::At(size_t x, size_t y) const {
        return pixels.At(x, y);
    }
    void Image::CopyFromBuffer(const uint32_t* buffer) {
        pixels.CopyFromBuffer(buffer);
    }
    bool Image::CopyFromBuffer(const Collection<uint32_t>& buffer) {
        return pixels.CopyFromBuffer(buffer);
    }
    bool Image::CopyFromBuffer(const Matrix<uint32_t>& buffer) {
        return pixels.CopyFromBuffer(buffer);
    }
    bool Image::CopyFromBuffer(const Image& buffer) {
        return pixels.CopyFromBuffer(buffer.pixels);
    }
    bool Image::CopyImage(const Image& image, ssize_t centerX, ssize_t centerY) {
        const size_t width = image.GetWidth();
        const size_t height = image.GetHeight();
        const ssize_t leftX = centerX - width / 2;
        const ssize_t topY = centerY - height / 2;
        const ssize_t maxX = Min<ssize_t>(GetWidth() - leftX, width);
        const ssize_t maxY = Min<ssize_t>(GetHeight() - topY, height);
        const size_t minX = Max<ssize_t>(-leftX, 0);
        const size_t minY = Max<ssize_t>(-topY, 0);
        for (ssize_t y = minY; y < maxY; y++)
            if (!pixels.CopyPartial(leftX + minX, leftX + maxX, topY + y, image.pixels.GetPointer() + y * width + minX)) return false;
        return true;
    }
    Image Image::Resize(size_t xMultiplier, size_t yMultiplier) const {
        const size_t width = GetWidth();
        const size_t height = GetHeight();
        Image ret = Image(width * xMultiplier, height * yMultiplier);
        for (size_t y1 = 0; y1 < height; y1++)
            for (size_t y2 = 0; y2 < yMultiplier; y2++)
                for (size_t x1 = 0; x1 < width; x1++)
                    for (size_t x2 = 0; x2 < xMultiplier; x2++)
                        ret.AtUnsafe(x1 * xMultiplier + x2, y1 * yMultiplier + y2) = AtUnsafe(x1, y1);
        return ret;
    }
    Image Image::Mirror(void) const {
        const size_t width = GetWidth();
        const size_t height = GetHeight();
        Image ret = Image(width, height);
        for (size_t y = 0; y < height; y++)
            for (size_t x = 0; x < width; x++) ret.AtUnsafe(x, y) = AtUnsafe(width - x - 1, y);
        return ret;
    }
    Image Image::RotateUpsideDown(void) const {
        const size_t width = GetWidth();
        const size_t height = GetHeight();
        Image ret = Image(width, height);
        for (size_t y = 0; y < height; y++)
            if (!ret.pixels.CopyRow(pixels, y, height - 1 - y)) return Image();
        return ret;
    }
    Image Image::SwapXY(void) const {
        const size_t width = GetWidth();
        const size_t height = GetHeight();
        Image ret = Image(height, width);
        for (size_t y = 0; y < width; y++)
            for (size_t x = 0; x < height; x++) ret.AtUnsafe(x, y) = AtUnsafe(y, x);
        return ret;
    }
    Image Image::SwapXYAndRotateUpsideDown(void) const {
        const size_t width = GetWidth();
        const size_t height = GetHeight();
        Image ret = Image(height, width);
        for (size_t y = 0; y < width; y++)
            for (size_t x = 0; x < height; x++) ret.AtUnsafe(x, y) = AtUnsafe(y, height - 1 - x);
        return ret;
    }
    Image Image::MakeWidthOdd(void) const {
        const size_t width = GetWidth();
        if (width % 2) return *this;
        const size_t width2 = width / 2;
        const size_t height = GetHeight();
        Image ret = Image(width + 1, height);
        for (size_t y = 0; y < height; y++) {
            for (size_t x = 0; x < width2; x++) {
                // TODO: Use memory copy
                ret.AtUnsafe(x, y) = AtUnsafe(x, y);
            }
            ret.AtUnsafe(width2, y) = ((uint64_t)AtUnsafe(width2 - 1, y) + AtUnsafe(width2, y)) / 2;
            for (size_t x = width2; x < width; x++) {
                // TODO: Use memory copy
                ret.AtUnsafe(x + 1, y) = AtUnsafe(x, y);
            }
        }
        return ret;
    }
    void Image::SetRectangle(ssize_t centerX, ssize_t centerY, size_t width, size_t height, uint32_t color) {
        const ssize_t leftX = centerX - width / 2;
        const ssize_t topY = centerY - height / 2;
        const ssize_t maxX = Min<ssize_t>(GetWidth() - leftX, width);
        const ssize_t maxY = Min<ssize_t>(GetHeight() - topY, height);
        const size_t minX = Max<ssize_t>(-leftX, 0);
        const size_t minY = Max<ssize_t>(-topY, 0);
        uint32_t* const buffer = pixels.GetPointer();
        const size_t imageHeight = pixels.GetHeight();
        for (ssize_t y = minY; y < maxY; y++) MemorySet32(buffer + (topY + y) * imageHeight + minX + leftX, maxX - minX, color);
    }
    bool Image::Equals(const Image& other) const {
        return pixels == other.pixels;
    }
}