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

#ifndef MathLib_Emulator_AML_Object_H
#define MathLib_Emulator_AML_Object_H
#include "../../Interfaces/Printable.hpp"

namespace MathLib {
    struct AMLObject : Printable {
        enum class Type {
            Normal,
            OperationRegion,
            Field,
        };
        AMLObject(void);
        AMLObject(const Sequence<char>& name);
        AMLObject(const Sequence<char>& name, const Sequence<uint64_t>& data);
        AMLObject(const Sequence<char>& name, const Sequence<uint64_t>& data, Type type);
        [[nodiscard]] Array<uint64_t> GetData(void) const;
        [[nodiscard]] bool AddChild(const AMLObject& child);
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override;
        [[nodiscard]] bool operator==(const AMLObject& other) const;
        [[nodiscard]] bool operator!=(const AMLObject& other) const;

        private:
        String name;
        Type type;
        Array<uint64_t> data;
        Array<AMLObject> children;
    };
}

#endif