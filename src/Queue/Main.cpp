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
#include <Job/ShiftingQueue.hpp>
#include <Job/QueueSystem.hpp>
#include <Job/FIFOQueue.hpp>
#include <Logger.hpp>

size_t uniqueID = 0;
struct Counting : MathLib::Job {
    Counting(void) : count(0), id(uniqueID++) {}
    [[nodiscard]] virtual MathLib::JobState RunInternal(void) override {
        const bool done = ++count == 2 *(GetState() + 1);
        LogString(MathLib::ToString(id, 10));
        LogString(": ");
        LogString(MathLib::ToString(count, 10));
        if (done) LogString(" (done)");
        LogChar('\n');
        if (done) {
            count = 0;
            return MathLib::JobState::Done;
        }
        return MathLib::JobState::Running;
    }

    private:
    size_t count;
    size_t id;
};
void Main(int, char**, MathLib::FileSystem&) {
    MathLib::QueueSystem system = MathLib::QueueSystem(MathLib::Graph(MathLib::MakeArray<MathLib::Edge>(
        MathLib::Edge(0, 1)
    )), MathLib::MakeArray<MathLib::Queue*>(
        new MathLib::ShiftingQueue(
            new MathLib::FIFOQueue(true), -1
        ),
        new MathLib::ShiftingQueue(
            new MathLib::FIFOQueue(true), 1
        )
    ), 0);
    for (size_t i = 0; i < 10; i++)
        if (!system.Add(new Counting())) MathLib::Panic("Failed to add new job");
    if (!system.Run()) MathLib::Panic("Failed to run system");
}