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

#ifndef MathLib_QueueSystem_H
#define MathLib_QueueSystem_H
#include "Queue.hpp"
#include "../Graph/Graph.hpp"

namespace MathLib {
    struct QueueSystem : Queue {
        QueueSystem(size_t inputQueue);
        QueueSystem(const Graph& graph, const Sequence<Queue*>& queue, size_t inputQueue);
        virtual ~QueueSystem(void) override;
        [[nodiscard]] bool Add(const Edge& edge);
        [[nodiscard]] bool Add(Queue* q);
        [[nodiscard]] virtual bool IsEmpty(void) const override;
        [[nodiscard]] virtual bool Add(Job* job) override;
        [[nodiscard]] virtual QueueState RunQueueInternal(void) override;

        private:
        [[nodiscard]] QueueState RunCurrentQueue(size_t current, WritableSequence<size_t>& visited);

        Graph graph;
        Array<Queue*> queue;
        size_t inputQueue;
    };
}

#endif