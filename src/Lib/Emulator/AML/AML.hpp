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

#ifndef MathLib_Emulator_AML_H
#define MathLib_Emulator_AML_H
#include "AMLOpcode.hpp"
#include "AMLObject.hpp"
#include "../Emulator.hpp"
#include "../../ACPI/DSDT.hpp"

namespace MathLib {
    struct AML : Emulator {
        AML(const Sequence<uint8_t>& memory);
        AML(const DSDT* dsdt);
        [[nodiscard]] virtual bool Reset(void) override;
        [[nodiscard]] virtual bool Run(void) override;
        [[nodiscard]] AMLObject GetRoot(void) const;

        private:
        [[nodiscard]] bool Run(AMLObject& object);
        [[nodiscard]] Expected<AMLOpcode> ParseOpcode(void);
        [[nodiscard]] Expected<uint32_t> ParsePackageLength(void);
        [[nodiscard]] Expected<String> ParseNameSegment(void);
        [[nodiscard]] Expected<String> ParseString(void);
        [[nodiscard]] Array<uint64_t> ParseComputetionalData(void);
        template <typename T>
        [[nodiscard]] Expected<T> Fetch(void) {
            const Expected<T> ret = ReadPositioned<T>(pc);
            if (ret.HasValue()) pc += sizeof(T);
            return ret;
        }

        size_t pc;
        AMLObject root;
    };
}

#endif