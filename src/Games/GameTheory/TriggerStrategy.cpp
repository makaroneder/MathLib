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

#include "TriggerStrategy.hpp"

TriggerStrategy::TriggerStrategy(bool strategy, Player& strategy1, Player& strategy2, const MathLib::Function<bool, bool, ssize_t, size_t>& switchCondition) : strategy1(strategy1), strategy2(strategy2), switchCondition(switchCondition), strategy(strategy) {}
size_t TriggerStrategy::GetMove(ssize_t score, size_t prevEnemyMove) {
    strategy = switchCondition(strategy, score, prevEnemyMove);
    return (strategy ? strategy2 : strategy1).GetMove(score, prevEnemyMove);
}