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

#include "ConstructorLogger.hpp"
#include "Logger.hpp"

namespace MathLib {
    size_t ConstructorLogger::currentID = 0;
    ConstructorLogger::ConstructorLogger(void) : id(currentID++) {
        LogChar('[');
        LogString(MathLib::ToString(id, 10));
        LogString("] constructed\n");
    }
    ConstructorLogger::ConstructorLogger(const ConstructorLogger& other) : id(currentID++) {
        LogChar('[');
        LogString(MathLib::ToString(id, 10));
        LogString("] copy constructed from [");
        LogString(MathLib::ToString(other.id, 10));
        LogString("]\n");
    }
    ConstructorLogger::ConstructorLogger(ConstructorLogger&& other) : id(currentID++) {
        LogChar('[');
        LogString(MathLib::ToString(id, 10));
        LogString("] move constructed from [");
        LogString(MathLib::ToString(other.id, 10));
        LogString("]\n");
    }
    ConstructorLogger::~ConstructorLogger(void) {
        LogChar('[');
        LogString(MathLib::ToString(id, 10));
        LogString("] deconstructed\n");
    }
    ConstructorLogger& ConstructorLogger::operator=(const ConstructorLogger& other) {
        LogChar('[');
        LogString(MathLib::ToString(id, 10));
        LogString("] copy assigned from [");
        LogString(MathLib::ToString(other.id, 10));
        LogString("]\n");
        return *this;
    }
    ConstructorLogger& ConstructorLogger::operator=(ConstructorLogger&& other) {
        LogChar('[');
        LogString(MathLib::ToString(id, 10));
        LogString("] move assigned from [");
        LogString(MathLib::ToString(other.id, 10));
        LogString("]\n");
        return *this;
    }
    bool ConstructorLogger::LessThanEqual(const ConstructorLogger& other) const {
        return id <= other.id;
    }
    String ConstructorLogger::ToString(const Sequence<char>&) const {
        return MathLib::ToString(id, 10);
    }
}