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

#ifndef Freestanding
#include "HostString.hpp"

namespace MathLib {
    HostString::HostString(void) {}
    HostString::HostString(const char* str) : string(str) {}
    HostString::HostString(const char* str, size_t size) : string(str, size) {}
    HostString::HostString(const std::string& str) : string(str) {}
    HostString::HostString(char chr) : string(1, chr) {}
    bool HostString::Add(const char& val) {
        string += val;
        return true;
    }
    bool HostString::Reset(void) {
        string.clear();
        return true;
    }
    size_t HostString::GetSize(void) const {
        return string.size();
    }
    char* HostString::GetValue(void) {
        return string.data();
    }
    const char* HostString::GetValue(void) const {
        return string.c_str();
    }
    bool HostString::LessThanEqual(const HostString& other) const {
        const size_t size1 = GetSize();
        const size_t size2 = other.GetSize();
        if (size1 < size2) return true;
        if (size1 > size2) return false;
        for (size_t i = 0; i < size1; i++) {
            if (string[i] < other.string[i]) return true;
            if (string[i] > other.string[i]) return false;
        }
        return true;
    }
    bool HostString::Equals(const char* const& other) const {
        return string == other;
    }
    std::string HostString::ToStdString(void) const {
        return string;
    }
    HostString& HostString::operator+=(const char* other) {
        string += other;
        return *this;
    }
    HostString HostString::operator+(const Sequence<char>& other) const {
        HostString tmp = string;
        tmp += other;
        return tmp;
    }
    HostString HostString::operator+(const char* other) const {
        HostString tmp = string;
        tmp += other;
        return tmp;
    }
    HostString HostString::operator+(char chr) const {
        HostString tmp = string;
        tmp += chr;
        return tmp;
    }
}

#endif