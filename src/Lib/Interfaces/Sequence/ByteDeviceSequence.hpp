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

#ifndef MathLib_Interfaces_Sequence_ByteDevice_H
#define MathLib_Interfaces_Sequence_ByteDevice_H
#include "../ByteDevice.hpp"

namespace MathLib {
    template <typename T>
    struct ByteDeviceSequence : WritableSequence<T> {
        ByteDeviceSequence(ByteDevice& device) : device(device) {}
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return device.GetSize() / sizeof(T);
        }
        [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
            return device.ReadPositioned<T>(index * sizeof(T)).GetOr(T());
        }
        [[nodiscard]] virtual bool SetUnsafe(size_t index, const T& value) override {
            return device.WritePositioned<T>(value, index * sizeof(T));
        }
        [[nodiscard]] virtual bool Add(const T& value) override {
            return device.WritePositioned<T>(value, device.GetSize());
        }
        [[nodiscard]] virtual bool Reset(void) override {
            return false;
        }

        private:
        ByteDevice& device;
    };
}

#endif