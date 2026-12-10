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

#include "ByteDevice.hpp"

namespace MathLib {
    ByteDevice::ByteDevice(void) : position(0) {}
    size_t ByteDevice::ReadSizedBuffer(void* buffer, size_t size) {
        const size_t s = ReadPositionedSizedBuffer(buffer, size, position);
        position += s;
        return s;
    }
    size_t ByteDevice::WriteSizedBuffer(const void* buffer, size_t size) {
        const size_t s = WritePositionedSizedBuffer(buffer, size, position);
        position += s;
        return s;
    }
    bool ByteDevice::Skip(size_t size) {
        position += size;
        return true;
    }
    bool ByteDevice::ReadPositionedBuffer(void* buffer, size_t size, size_t position) {
        return ReadPositionedSizedBuffer(buffer, size, position) == size;
    }
    bool ByteDevice::WritePositionedBuffer(const void* buffer, size_t size, size_t position) {
        return WritePositionedSizedBuffer(buffer, size, position) == size;
    }
    bool ByteDevice::Seek(ssize_t offset, SeekMode mode) {
        switch (mode) {
            case SeekMode::Set: {
                if (offset < 0) return false;
                position = offset;
                break;
            }
            case SeekMode::Current: {
                position += offset;
                break;
            }
            case SeekMode::End: {
                const size_t size = GetSize();
                if (offset < 0 || size < (size_t)offset) return false;
                position = size - offset;
                break;
            }
            default: return false;
        }
        return true;
    }
    size_t ByteDevice::Tell(void) const {
        return position;
    }
    size_t ByteDevice::GetSizeLeft(void) const {
        return GetSize() - position;
    }
    bool ByteDevice::CopyTo(Writable& dst) {
        const size_t size = GetSize();
        uint8_t buffer[size];
        return ReadBuffer(buffer, size) && dst.WriteBuffer(buffer, size);
    }
}