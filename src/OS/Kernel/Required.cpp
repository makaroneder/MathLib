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

#include <Host.hpp>

struct AtExitFunction : MathLib::Comparable<void*> {
    using Function = void (*)(void*);
    Function function;
    void* arg;
    void* dso;

    AtExitFunction(Function function = nullptr, void* arg = nullptr, void* dso = nullptr);
    void operator()(void);
    [[nodiscard]] virtual bool Equals(void* const& other) const override;
};
AtExitFunction atExitFunctions[128];
size_t atExitFunctionCount = 0;

AtExitFunction::AtExitFunction(Function function, void* arg, void* dso) : function(function), arg(arg), dso(dso) {}
bool AtExitFunction::Equals(void* const& func) const {
    return function == func || !func;
}
void AtExitFunction::operator()(void) {
    if (function) function(arg);
    function = nullptr;
}
extern "C" int __cxa_atexit(AtExitFunction::Function function, void* arg, void* dso) {
    if (atExitFunctionCount >= SizeOfArray(atExitFunctions)) return -1;
    atExitFunctions[atExitFunctionCount++] = AtExitFunction(function, arg, dso);
    return 0;
}
extern "C" void __cxa_finalize(void* function) {
    size_t i = atExitFunctionCount;
    while (i--)
        if (atExitFunctions[i] == function) atExitFunctions[i]();
}
uintptr_t __stack_chk_guard = 0x2137699642012345;
extern "C" [[noreturn]] void __stack_chk_fail(void) {
    MathLib::Panic("Stack smashing detected");
}
extern "C" void __cxa_pure_virtual(void) {
    MathLib::Panic("Pure virtual function called");
}