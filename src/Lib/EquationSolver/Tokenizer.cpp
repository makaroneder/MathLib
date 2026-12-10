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

#include "Tokenizer.hpp"
#include "../Host.hpp"

namespace MathLib {
    Node::Type GetType(const Sequence<char>& str, size_t& i) {
        SkipWhiteSpace(str, i);
        if (str.GetSize() <= i) return Node::Type::None;
        switch (str.At(i++)) {
            case ',': return Node::Type::Comma;
            case '=': {
                if (i < str.GetSize() && str.At(i) == '=') {
                    i++;
                    return Node::Type::LogicalEqual;
                }
                else return Node::Type::Equal;
            }
            case '+': return Node::Type::Add;
            case '-': return Node::Type::Sub;
            case '*': return Node::Type::Mul;
            case '/': return Node::Type::Div;
            case '^': return Node::Type::Pow;
            case '$': {
                if (i < str.GetSize() && str.At(i) == '=') {
                    i++;
                    return Node::Type::DynamicEqual;
                }
                else return Node::Type::Root;
            }
            case '!': {
                if (i < str.GetSize() && str.At(i) == '=') {
                    i++;
                    return Node::Type::LogicalNotEqual;
                }
                else return Node::Type::Factorial;
            }
            case '<': {
                if (i < str.GetSize() && str.At(i) == '=') {
                    i++;
                    return Node::Type::LessThanEqual;
                }
                else return Node::Type::LessThan;
            }
            case '>': {
                if (i < str.GetSize() && str.At(i) == '=') {
                    i++;
                    return Node::Type::GreaterThanEqual;
                }
                else return Node::Type::GreaterThan;
            }
            default: return Node::Type::None;
        }
    }
    Node* TokenizeInternal(const Sequence<char>& str, size_t& i);
    Node* TokenizeComma(const Sequence<char>& str, size_t& i) {
        Node* ret = TokenizeInternal(str, i);
        SkipWhiteSpace(str, i);
        while (i < str.GetSize() && str.At(i) == ',') {
            const Node::Type type = GetType(str, i);
            ret = new Node(type, ""_M, ret, TokenizeInternal(str, i));
        }
        return ret;
    }
    Node* TokenizeData(const Sequence<char>& str, size_t& i) {
        SkipWhiteSpace(str, i);
        if (IsDigit(str.At(i))) {
            String ret = "";
            while (i < str.GetSize() && (IsDigit(str.At(i)) || str.At(i) == '.' || str.At(i) == 'e')) ret += str.At(i++);
            if (str.At(i) == 'i') {
                i++;
                return new Node(Node::Type::Constant, "0 + "_M + ret + 'i');
            }
            return new Node(Node::Type::Constant, ret);
        }
        else if (IsAlpha(str.At(i))) {
            String name = "";
            while (i < str.GetSize() && IsAlphaDigit(str.At(i))) name += str.At(i++);
            SkipWhiteSpace(str, i);
            if (i < str.GetSize() && str.At(i) == ':') {
                i++;
                return new Node(Node::Type::Variable, name, TokenizeData(str, i));
            }
            if (i < str.GetSize() && str.At(i) == '(') {
                i++;
                Node* ret = TokenizeComma(str, i);
                if (!ret) return nullptr;
                SkipWhiteSpace(str, i);
                if (str.At(i) != ')') {
                    delete ret;
                    return nullptr;
                }
                i++;
                for (size_t j = 0; j < SizeOfArray(Node::keywords); j++)
                    if (name == Node::keywords[j]) return new Node(Node::Type::Keyword, name, ret);
                SkipWhiteSpace(str, i);
                if (i < str.GetSize() && str.At(i) == ':') {
                    i++;
                    return new Node(Node::Type::Function, name, ret, TokenizeData(str, i));
                }
                return new Node(Node::Type::Function, name, ret);
            }
            if (name == "i") return new Node(Node::Type::Constant, "0 + 1i"_M);
            return new Node(Node::Type::Variable, name);
        }
        else if (str.At(i) == '"') {
            i++;
            String ret = "";
            while (str.At(i) != '"') ret += str.At(i++);
            i++;
            return new Node(Node::Type::String, ret);
        }
        else if (str.At(i) == '{') {
            i++;
            Node* ret = TokenizeComma(str, i);
            if (!ret) return nullptr;
            SkipWhiteSpace(str, i);
            if (str.At(i) != '}') {
                delete ret;
                return nullptr;
            }
            i++;
            return new Node(Node::Type::Array, ""_M, ret);
        }
        else if (str.At(i) == '[') {
            i++;
            SkipWhiteSpace(str, i);
            bool runtime = false;
            if (str.At(i) == '!') {
                runtime = true;
                i++;
            }
            Node* ret = TokenizeComma(str, i);
            if (!ret) return nullptr;
            SkipWhiteSpace(str, i);
            if (str.At(i) != ']') {
                delete ret;
                return nullptr;
            }
            i++;
            return new Node(Node::Type::Program, ToString(runtime), ret);
        }
        else if (str.At(i) == '(') {
            i++;
            Node* ret = TokenizeInternal(str, i);
            if (!ret) return nullptr;
            SkipWhiteSpace(str, i);
            if (str.At(i) != ')') {
                delete ret;
                return nullptr;
            }
            i++;
            return ret;
        }
        else if (str.At(i) == '|') {
            i++;
            Node* ret = TokenizeInternal(str, i);
            if (!ret) return nullptr;
            if (str.At(i) != '|') {
                delete ret;
                return nullptr;
            }
            i++;
            return new Node(Node::Type::Absolute, ""_M, ret);
        }
        else if (str.At(i) == '-') {
            i++;
            Node* ret = TokenizeInternal(str, i);
            return ret ? new Node(Node::Type::Mul, ""_M, new Node(Node::Type::Constant, "-1"_M), ret) : nullptr;
        }
        else return nullptr;
    }

    #define TokenizeLayer(func, req, next)                                      \
    Node* Tokenize##func(const Sequence<char>& str, size_t& i) {                \
        Node* ret = Tokenize##next(str, i);                                     \
        SkipWhiteSpace(str, i);                                                 \
        size_t tmp = i;                                                         \
        Node::Type type = GetType(str, i);                                      \
        i = tmp;                                                                \
        while (i < str.GetSize() && (req)) {                                    \
            const Node::Type currentType = GetType(str, i);                     \
            ret = new Node(currentType, ""_M, ret, Tokenize##next(str, i));     \
            if (!ret) return nullptr;                                           \
            tmp = i;                                                            \
            type = GetType(str, i);                                             \
            i = tmp;                                                            \
        }                                                                       \
        return ret;                                                             \
    }
    Node* TokenizeIndex(const Sequence<char>& str, size_t& i) {
        Node* ret = TokenizeData(str, i);
        SkipWhiteSpace(str, i);
        if (i < str.GetSize() && str.At(i) == '[') {
            i++;
            ret = new Node(Node::Type::Index, ""_M, ret, TokenizeInternal(str, i));
            SkipWhiteSpace(str, i);
            if (str.At(i) != ']') {
                delete ret;
                return nullptr;
            }
            i++;
        }
        return ret;
    }
    Node* TokenizeFactorial(const Sequence<char>& str, size_t& i) {
        Node* ret = TokenizeIndex(str, i);
        size_t tmp = i;
        const Node::Type type = GetType(str, i);
        if (type == Node::Type::Factorial) ret = new Node(type, ""_M, ret);
        else i = tmp;
        return ret;
    }
    TokenizeLayer(Exponentiation, type == Node::Type::Pow || type == Node::Type::Root, Factorial)
    TokenizeLayer(Multiplication, type == Node::Type::Mul || type == Node::Type::Div, Exponentiation)
    TokenizeLayer(Addition, type == Node::Type::Add || type == Node::Type::Sub, Multiplication)
    TokenizeLayer(Relationality, type == Node::Type::LessThan || type == Node::Type::GreaterThan || type == Node::Type::LessThanEqual || type == Node::Type::GreaterThanEqual, Addition)
    TokenizeLayer(Equality, type == Node::Type::LogicalEqual || type == Node::Type::LogicalNotEqual, Relationality)
    TokenizeLayer(Assignment, type == Node::Type::DynamicEqual || type == Node::Type::Equal, Equality)
    Node* TokenizeInternal(const Sequence<char>& str, size_t& i) {
        return TokenizeAssignment(str, i);
    }
    Node* Tokenize(const Sequence<char>& str) {
        size_t i = 0;
        Node* ret = TokenizeInternal(str, i);
        while (i < str.GetSize() && ret)
            ret = new Node(Node::Type::Comma, ""_M, ret, TokenizeInternal(str, i));
        return ret;
    }
}