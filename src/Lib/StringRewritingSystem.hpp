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

#ifndef MathLib_StringRewritingSystem_H
#define MathLib_StringRewritingSystem_H
#include "StringRewritingSystemRule.hpp"

namespace MathLib {
    template <typename T>
    struct StringRewritingSystem {
        StringRewritingSystem(const Array<StringRewritingSystemRule<T>>& rules) : rules(rules) {}
        Array<T> Rewrite(const Sequence<T>& sequence) {
            Array<T> ret = CollectionToArray<T>(sequence);
            while (true) {
                bool found = false;
                for (const StringRewritingSystemRule<T>& rule : rules) {
                    const size_t start = ret.Find(rule.input);
                    if (start == SIZE_MAX) continue;
                    const size_t end = start + rule.input.GetSize();
                    Array<T> tmp = Array<T>(start + ret.GetSize() - end + rule.output.GetSize());
                    for (size_t i = 0; i < start; i++) tmp.At(i) = ret.At(i);
                    for (size_t i = 0; i < rule.output.GetSize(); i++) tmp.At(i + start) = rule.output.At(i);
                    for (size_t i = end; i < ret.GetSize(); i++) tmp.At(i + start + rule.output.GetSize() - end) = ret.At(i);
                    ret = tmp;
                    found = true;
                    break;
                }
                if (!found) break;
            }
            return ret;
        }
    
        private:
        Array<StringRewritingSystemRule<T>> rules;
    };
}

#endif