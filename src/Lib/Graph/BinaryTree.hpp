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

#ifndef MathLib_Graph_BinaryTree_H
#define MathLib_Graph_BinaryTree_H
#include "../Interfaces/Printable.hpp"

namespace MathLib {
    template <typename T>
    struct BinaryTree : Printable {
        BinaryTree(void) : data(T()), left(nullptr), right(nullptr) {}
        BinaryTree(const T& data) : data(data), left(nullptr), right(nullptr) {}
        ~BinaryTree(void) {
            if (left) delete left;
            if (right) delete right;
        }
        [[nodiscard]] bool IsEmpty(void) const {
            return !left && !right;
        }
        [[nodiscard]] BinaryTree<T>* Recreate(void) const {
            BinaryTree<T>* ret = new BinaryTree<T>(data);
            if (!ret) return nullptr;
            if (left) ret->left = left->Recreate();
            if (right) ret->right = right->Recreate();
            return ret;
        }
        [[nodiscard]] T GetData(void) const {
            return data;
        }
        [[nodiscard]] T& GetData(void) {
            return data;
        }
        [[nodiscard]] BinaryTree<T>* Get(bool left_) {
            return left_ ? left : right;
        }
        void Set(BinaryTree<T>* child, bool left_) {
            BinaryTree<T>*& target = left_ ? left : right;
            if (target) delete target;
            target = child;
        }
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override {
            return "{\n"_M +
                padding + "\tData: " + Formatter<T>::ToString(data) + '\n' +
                (left ? ('\t'_M + padding + "Left: "_M + left->ToString('\t'_M + padding) + '\n') : "") +
                (right ? ('\t'_M + padding + "Right: "_M + right->ToString('\t'_M + padding) + '\n') : "") +
            padding + '}';
        }

        private:
        T data;
        BinaryTree<T>* left;
        BinaryTree<T>* right;
    };
}

#endif