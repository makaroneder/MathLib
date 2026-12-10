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

#ifndef MathLib_Image_Video_H
#define MathLib_Image_Video_H
#include "Frame.hpp"

namespace MathLib {
    struct Video : Collection<Frame> {
        Video(void);
        Video(const Array<Frame>& frames);
        [[nodiscard]] virtual bool Add(const Frame& value) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual Frame* GetValue(void) override;
        [[nodiscard]] virtual const Frame* GetValue(void) const override;
        [[nodiscard]] size_t GetWidth(void) const;
        [[nodiscard]] size_t GetHeight(void) const;
        [[nodiscard]] Array<num_t> GetDurations(void) const;
        void SetDurations(const Function<num_t, size_t>& durations);
        void Resize(size_t xMultiplier, size_t yMultiplier);
        [[nodiscard]] Video Mirror(void) const;
        [[nodiscard]] Video RotateUpsideDown(void) const;
        [[nodiscard]] Video SwapXY(void) const;
        [[nodiscard]] Video SwapXYAndRotateUpsideDown(void) const;
        [[nodiscard]] Video MakeWidthOdd(void) const;
        [[nodiscard]] Video Sub(const Interval<size_t>& interval) const;

        protected:
        Array<Frame> frames;
    };
}

#endif