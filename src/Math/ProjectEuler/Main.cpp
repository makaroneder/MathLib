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

#include <FileSystem/FileSystem.hpp>
#include <Tests/Test.hpp>
#include <Logger.hpp>

size_t Problem1(size_t limit) {
    const size_t limit3 = --limit / 3;
    const size_t limit5 = limit / 5;
    const size_t limit15 = limit / 15;
    const size_t sum1 = limit3 * (limit3 + 1);
    const size_t sum2 = limit5 * (limit5 + 1);
    const size_t sum3 = limit15 * (limit15 + 1);
    return (sum1 * 3 + sum2 * 5 - sum3 * 15) / 2;
}
size_t Problem2(size_t limit) {
    size_t ret = 0;
    size_t prev = 1;
    size_t curr = 2;
    for (size_t i = 0; curr < limit; i++) {
        if (!(curr % 2)) ret += curr;
        const size_t tmp = curr;
        curr += prev;
        prev = tmp;
    }
    return ret;
}
size_t Problem3(size_t limit) {
    const size_t lim = MathLib::Sqrt(limit);
    for (size_t i = 2; i < lim; i++) {
        if (!(limit % i)) {
            while (true) {
                limit /= i;
                if (limit % i) break;
            }
            const size_t tmp = Problem3(limit);
            return tmp == 1 ? limit : tmp;
        }
    }
    return 1;
}
void Main(int, char**, MathLib::FileSystem&) {
    MathLib::Test test;
    TestOperation(test, Problem1(10) == 23);
    TestOperation(test, Problem2(90) == 2 + 8 + 34);
    TestOperation(test, Problem3(13195) == 29);
    LogString("1) ");
    LogString(MathLib::ToString(Problem1(1000), 10));
    LogChar('\n');
    LogString("2) ");
    LogString(MathLib::ToString(Problem2(4000000), 10));
    LogChar('\n');
    LogString("3) ");
    LogString(MathLib::ToString(Problem3(600851475143), 10));
    LogString("\n-----------\n");
    LogString(test.ToString());
    LogChar('\n');
}