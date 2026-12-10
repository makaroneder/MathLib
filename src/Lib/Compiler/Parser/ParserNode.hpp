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

#ifndef MathLib_Compiler_Parser_Node_H
#define MathLib_Compiler_Parser_Node_H
#include "../../Interfaces/Printable.hpp"

namespace MathLib {
    struct ParserNode : Collection<ParserNode>, Printable {
        ParserNode(void);
        ParserNode(size_t type);
        ParserNode(size_t type, const Sequence<char>& value);
        ParserNode(size_t type, const Sequence<char>& value, const Sequence<ParserNode>& children);
        [[nodiscard]] size_t GetType(void) const;
        [[nodiscard]] String GetData(void) const;
        void Replace(const ParserNode& element, const ParserNode& replacement);
        void ReplaceValue(const Sequence<char>& element, const Sequence<char>& replacement);
        void ModifyValue(const Function<String, const Sequence<char>&>& func);
        [[nodiscard]] virtual bool Add(const ParserNode& val) override;
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual ParserNode* GetValue(void) override;
        [[nodiscard]] virtual const ParserNode* GetValue(void) const override;
        [[nodiscard]] virtual size_t GetSize(void) const override;
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const ParserNode& other) const;
        [[nodiscard]] bool operator!=(const ParserNode& other) const;

        private:
        String value;
        Array<ParserNode> children;
        size_t type;
    };
}

#endif