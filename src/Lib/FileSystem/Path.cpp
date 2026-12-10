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

#include "Path.hpp"
#include "../Interfaces/Sequence/SubSequence.hpp"

namespace MathLib {
    String RemoveLastPathElement(const Sequence<char>& path) {
        const size_t size = path.GetSize();
        String ret;
        String tmp;
        bool add = false;
        for (size_t i = 0; i < size; i++) {
            const char chr = path.At(i);
            if (chr == '/' && i + 1 != size) {
                if (add) ret += '/';
                add = true;
                ret += tmp;
                tmp = "";
            }
            else tmp += chr;
        }
        return ret;
    }
    String AppendPath(const Sequence<char>& path1, const Sequence<char>& path2) {
        const size_t size = path2.GetSize();
        String ret = CollectionToString(path1);
        String tmp;
        bool add = !ret.IsEmpty() && ret.At(ret.GetSize() - 1) != '/';
        for (size_t i = 0; i < size; i++) {
            const char chr = path2.At(i);
            if (chr == '/' || i + 1 == size) {
                if (chr != '/') tmp += chr;
                if (tmp == "..") ret = RemoveLastPathElement(ret);
                else {
                    if (add) ret += '/';
                    ret += tmp;
                }
                add = true;
                tmp = "";
            }
            else tmp += chr;
        }
        return ret;
    }
    SingleTypePair<String> PopFirstPathElement(const Sequence<char>& path) {
        const size_t size = path.GetSize();
        if (!size) return SingleTypePair<String>();
        size_t i = 0;
        if (path.AtUnsafe(i) == '/') i++;
        String ret1 = "";
        while (i < size) {
            const char chr = path.AtUnsafe(i++);
            if (chr == '/') break;
            ret1 += chr;
        }
        String ret2 = "";
        while (i < size) {
            const char chr = path.AtUnsafe(i++);
            if (i + 1 != size || chr != '/') ret2 += chr;
        }
        return SingleTypePair<String>(ret1, ret2);
    }
    String RemoveBasePath(const Sequence<char>& basePath, const Sequence<char>& path) {
        String tmp = CollectionToString(path);
        String bp = CollectionToString(basePath);
        while (!bp.IsEmpty()) {
            if (tmp.IsEmpty()) return "";
            const SingleTypePair<String> tmpPair = PopFirstPathElement(tmp);
            const SingleTypePair<String> bpPair = PopFirstPathElement(bp);
            if (tmpPair.first != bpPair.first) return "";
            tmp = tmpPair.second;
            bp = bpPair.second;
        }
        return tmp;
    }
    SingleTypePair<String> RemoveBasePathAndPopFirstPathElement(const Sequence<char>& basePath, const Sequence<char>& path) {
        return PopFirstPathElement(RemoveBasePath(basePath, path));
    }
}