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

#ifndef MathLib_Bitmap_H
#define MathLib_Bitmap_H
#include "Interfaces/Sequence/ByteArray.hpp"

namespace MathLib {
    struct Bitmap : WritableSequence<bool>, Saveable {
        using WritableSequence<bool>::Add;
        Bitmap(void);
        Bitmap(size_t size);
        Bitmap(const Sequence<bool>& data);
        Bitmap(const Sequence<uint8_t>& array);
        Bitmap(const Sequence<uint8_t>& array, uint8_t lastByteSize);
        void Fill(bool value);
        [[nodiscard]] bool IsFilledWith(bool value) const;
        [[nodiscard]] Array<uint8_t> GetArray(void) const;
        [[nodiscard]] uint8_t GetLastByteSize(void) const;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual bool AtUnsafe(size_t index) const override;
        [[nodiscard]] virtual bool Add(const bool& value) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] bool Flip(size_t index);
        [[nodiscard]] Expected<bool> Get(size_t index) const;
        [[nodiscard]] virtual bool SetUnsafe(size_t index, const bool& value) override;
        [[nodiscard]] uint64_t Read(size_t index, uint8_t bits) const;
        [[nodiscard]] virtual bool Save(Writable& file) const override;
        [[nodiscard]] virtual bool Load(Readable& file) override;
        [[nodiscard]] Bitmap operator~(void) const;
        [[nodiscard]] Bitmap operator^(const Bitmap& other) const;
        [[nodiscard]] Bitmap operator|(const Bitmap& other) const;
        [[nodiscard]] Bitmap operator&(const Bitmap& other) const;
        Bitmap& operator^=(const Bitmap& other);
        Bitmap& operator|=(const Bitmap& other);
        Bitmap& operator&=(const Bitmap& other);

        private:
        [[nodiscard]] uint8_t GetLastByteMask(void) const;

        ByteArray array;
        uint8_t lastByteSize;
    };
    Bitmap MakeBitmap(bool arg);
    template <typename... Args>
    Bitmap MakeBitmap(bool arg, Args... args) {
        Bitmap ret = MakeBitmap(arg);
        return ret.AddSequence(MakeBitmap(args...)) ? ret : Bitmap();
    }
}

#endif