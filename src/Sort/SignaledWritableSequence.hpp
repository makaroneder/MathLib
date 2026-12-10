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

#ifndef SignaledWritableSequence_H
#define SignaledWritableSequence_H
#include <Interfaces/Sequence/WritableSequence.hpp>

template <typename T>
struct SignaledWritableSequence : MathLib::WritableSequence<T> {
    SignaledWritableSequence(MathLib::WritableSequence<T>& base, const MathLib::Function<bool, size_t, T>& function) : base(base), function(function) {}
    [[nodiscard]] virtual size_t GetSize(void) const override {
        return base.GetSize();
    }
    [[nodiscard]] virtual T AtUnsafe(size_t index) const override {
        return base.AtUnsafe(index);
    }
    [[nodiscard]] virtual bool SetUnsafe(size_t index, const T& value) override {
        return base.SetUnsafe(index, value) && function(index, value);
    }
    [[nodiscard]] virtual bool Add(const T& value) override {
        return base.Add(value);
    }
    [[nodiscard]] virtual bool Reset(void) override {
        return base.Reset();
    }

    private:
    MathLib::WritableSequence<T>& base;
    const MathLib::Function<bool, size_t, T>& function;
};

#endif