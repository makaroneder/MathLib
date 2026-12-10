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
#ifndef MathLib_Libc_HostString_H
#define MathLib_Libc_HostString_H
#include "../Interfaces/Sequence/Collection.hpp"
#include "../Interfaces/Orderable.hpp"
#include <string>

namespace MathLib {
    struct HostString;
    struct HostString : Collection<char>, Orderable<HostString>, Comparable<const char*> {
        using Sequence<char>::operator==;
        using Sequence<char>::operator!=;
        using Comparable<const char*>::operator==;
        using Comparable<const char*>::operator!=;
        using Collection<char>::operator+=;
        HostString(void);
        HostString(const char* str);
        HostString(const char* str, size_t size);
        HostString(const std::string& str);
        HostString(char chr);
        [[nodiscard]] virtual bool Add(const char& val) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual char* GetValue(void) override;
        [[nodiscard]] virtual const char* GetValue(void) const override;
        [[nodiscard]] virtual bool LessThanEqual(const HostString& other) const override;
        [[nodiscard]] virtual bool Equals(const char* const& other) const override;
        [[nodiscard]] std::string ToStdString(void) const;
        HostString& operator+=(const char* other);
        [[nodiscard]] HostString operator+(const Sequence<char>& other) const;
        [[nodiscard]] HostString operator+(const char* other) const;
        [[nodiscard]] HostString operator+(char chr) const;

        private:
        std::string string;
    };
}

#endif
#endif