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

#ifndef Thread_H
#define Thread_H
#include <Interfaces/Function.hpp>
#include <thread>

template <typename... Args>
struct Thread {
    void Run(const MathLib::Function<void, Args...>& func, Args... args) {
        thread = std::thread([&func, args...](void) -> void {
            func(args...);
        });
    }
    void Join(void) {
        thread.join();
    }

    private:
    std::thread thread;
};

#endif