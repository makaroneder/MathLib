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

#ifndef TestCase_H
#define TestCase_H
#include "TestResult.hpp"
#include <Cryptography/Cipher/AES.hpp>

struct TestCase : MathLib::Printable {
    enum class ModeOfOperation : uint8_t {
        CBC,
        ECB,
        OFB,
    };

    TestCase(const MathLib::Sequence<char>& str);
    [[nodiscard]] bool IsValid(void) const;
    [[nodiscard]] size_t GetTests(void) const;
    [[nodiscard]] MathLib::CipherKey MakeKey(size_t i) const;
    [[nodiscard]] bool IsOkay(size_t i) const;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;

    private:
    MathLib::String name;
    MathLib::Array<TestResult> results;
    MathLib::AES::Rounds rounds;
    ModeOfOperation modeOfOperation;
    bool valid;
};

#endif