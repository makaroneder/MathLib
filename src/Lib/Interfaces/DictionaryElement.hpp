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

#ifndef MathLib_Interfaces_DictionaryElement_H
#define MathLib_Interfaces_DictionaryElement_H
#include "Printable.hpp"

namespace MathLib {
    template <typename Key, typename Value>
    struct DictionaryElement : Printable {
        Value value;

        DictionaryElement(void) : value(), key() {}
        DictionaryElement(const Key& key, const Value& value) : value(value), key(key) {}
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override {
            return Formatter<Key>::ToString(key, padding) + ": " + Formatter<Value>::ToString(value);
        }
        [[nodiscard]] bool IsValidKey(const Key& k) const {
            return key == k;
        }
        [[nodiscard]] bool Replace(const DictionaryElement<Key, Value>& other) {
            if (key != other.key) return false;
            value = other.value;
            return true;
        }
        [[nodiscard]] Key GetKey(void) const {
            return key;
        }
        [[nodiscard]] bool operator==(const DictionaryElement<Key, Value>& other) const {
            return value == other.value;
        }
        [[nodiscard]] bool operator!=(const DictionaryElement<Key, Value>& other) const {
            return !(*this == other);
        }

        private:
        Key key;
    };
}

#endif