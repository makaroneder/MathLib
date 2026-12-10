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

#ifndef TriggerStrategy_H
#define TriggerStrategy_H
#include "Player.hpp"

struct TriggerStrategy : Player {
    TriggerStrategy(bool strategy, Player& strategy1, Player& strategy2, const MathLib::Function<bool, bool, ssize_t, size_t>& switchCondition);
    [[nodiscard]] virtual size_t GetMove(ssize_t score, size_t prevEnemyMove) override;

    private:
    Player& strategy1;
    Player& strategy2;
    const MathLib::Function<bool, bool, ssize_t, size_t>& switchCondition;
    bool strategy;
};

#endif