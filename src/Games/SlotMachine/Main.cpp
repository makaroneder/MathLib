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

#include "Symbol.hpp"
#include "Consumable.hpp"
#include <Interfaces/Sequence/VariadicSequence.hpp>
#include <WindowManager.hpp>
#include <Font/PSF1.hpp>
#include <Defer.hpp>
#include <Pair.hpp>
#include <iostream>

void Main(int, char**, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager) {
    #ifndef Debug
    srand(time(nullptr));
    #endif
    MathLib::PSF1 font;
    if (!font.LoadFromPath(fs, "Data/Fonts/zap-light16.psf"_M)) MathLib::Panic("Failed to load PSF1 font");
    const MathLib::String path = "Data/SlotMachine/";
    const Symbol symbols[] = {
        Symbol(fs, path + "Nothing.obj", "Nothing"_M, MathLib::VariadicSequence<size_t, 0, 0, 0>()),
        Symbol(fs, path + "Money.obj", "Money"_M, MathLib::VariadicSequence<size_t, 2, 5, 10>()),
        Symbol(fs, path + "Bell.obj", "Bell"_M, MathLib::VariadicSequence<size_t, 0, 0, 10>()),
        Symbol(fs, path + "Bar.obj", "Bar"_M, MathLib::VariadicSequence<size_t, 0, 0, 20>()),
        Symbol(fs, path + "7.obj", "7"_M, MathLib::VariadicSequence<size_t, 0, 0, 30>()),
        Symbol(fs, path + "Lemon.obj", "Lemon"_M, MathLib::VariadicSequence<size_t, 0, 0, 40>()),
        Symbol(fs, path + "Banana.obj", "Banana"_M, MathLib::VariadicSequence<size_t, 0, 0, 60>()),
        Symbol(fs, path + "Orange.obj", "Orange"_M, MathLib::VariadicSequence<size_t, 0, 0, 100>()),
    };
    const Consumable consumables[] = {
        Consumable(fs, path + "NormalWater.obj", Consumable::Type::RewardMultiplier, 2, 6000),
        Consumable(fs, path + "PickleWater.obj", Consumable::Type::BetIncreaser, 10, 100),
        Consumable(fs, path + "TapWater.obj", Consumable::Type::BetIncreaser, -10, 100),
        Consumable(fs, path + "FancyWater.obj", Consumable::Type::RewardRankIncreaser, 1, 4000),
    };
    MathLib::WavefrontObject<MathLib::num_t> machine = MathLib::WavefrontObject<MathLib::num_t>(MathLib::CreateVector<MathLib::num_t>(0, 0, 0));
    if (!machine.LoadFromPath(fs, path + "Machine.obj")) MathLib::Panic("Failed to load wavefront object");
    MathLib::Renderer* renderer = windowManager.MakeRenderer("Slot machine", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    ssize_t score = 100000;
    MathLib::Array<size_t> symbolIndexes = MathLib::Array<size_t>(3);
    MathLib::num_t specialTime = 0;
    MathLib::num_t prevTime = MathLib::GetTime();
    size_t bet = 50;
    size_t multiplier = 1;
    size_t rankIncreaser = 0;
    bool update = true;
    while (true) {
        const MathLib::num_t currTime = MathLib::GetTime();
        const MathLib::num_t deltaTime = currTime - prevTime;
        std::cout << 1 / deltaTime << std::endl;
        prevTime = currTime;
        if (update) {
            renderer->Fill(0);
            for (size_t i = 0; i < SizeOfArray(consumables); i++) {
                Consumable tmp = consumables[i];
                const MathLib::num_t y = ((ssize_t)i - 1) * 1.3;
                tmp.position = MathLib::CreateVector<MathLib::num_t>(-3, y, 0);
                renderer->Puts<MathLib::num_t>(MathLib::ToString(SizeOfArray(consumables) - i) + ")", font, MathLib::CreateVector<MathLib::num_t>(-3.5, y, 0), 0xff0000ff, 0);
                renderer->DrawShape<MathLib::num_t>(tmp, MathLib::CreateVector<MathLib::num_t>(0, 0, 0), 0xff0000ff);
            }
            renderer->Puts<MathLib::num_t>("Score: "_M + MathLib::ToString(score) + "\nBet: " + MathLib::ToString(bet), font, MathLib::CreateVector<MathLib::num_t>(0, -0.6, 0), 0xff0000ff, 0);
            for (size_t i = 0; i < symbolIndexes.GetSize(); i++) {
                Symbol tmp = symbols[symbolIndexes.At(i)];
                tmp.position = MathLib::CreateVector<MathLib::num_t>(((ssize_t)i - 1) * 0.6, 0.55, 0);
                renderer->DrawShape<MathLib::num_t>(tmp, MathLib::CreateVector<MathLib::num_t>(0, 0, MathLib::IsNaN(specialTime) ? 0 : specialTime), MathLib::IsNaN(specialTime) ? 0x0000ffff : MathLib::GetRainbow<MathLib::num_t>(specialTime));
            }
            renderer->DrawShape<MathLib::num_t>(machine, MathLib::CreateVector<MathLib::num_t>(0, 0, 0), 0x00ff00ff);
            update = !MathLib::IsNaN(specialTime);
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::KeyPressed && event.pressed) {
            switch (event.key) {
                case ' ': {
                    update = true;
                    specialTime = MathLib::nan;
                    bool special = true;
                    symbolIndexes = MathLib::Array<size_t>(3);
                    for (size_t& i : symbolIndexes) i = MathLib::Round(MathLib::RandomNumber<MathLib::num_t>(0, SizeOfArray(symbols) - 1));
                    for (size_t i = 0; i < symbolIndexes.GetSize() - 1 && special; i++)
                        special = symbolIndexes.At(i) == symbolIndexes.At(i + 1);
                    if (special) specialTime = 0;
                    MathLib::Array<MathLib::Pair<Symbol, size_t>> scores;
                    for (const size_t& i : symbolIndexes) {
                        bool found = false;
                        for (size_t j = 0; j < scores.GetSize(); j++) {
                            if (scores.At(j).first == symbols[i]) {
                                scores.At(j).second++;
                                found = true;
                                break;
                            }
                        }
                        if (!found && !scores.Add(MathLib::Pair<Symbol, size_t>(symbols[i], 0))) MathLib::Panic("Failed to add score");
                    }
                    score -= bet;
                    for (const MathLib::Pair<Symbol, size_t>& pair : scores) score += multiplier * bet * pair.first.multiplier.At(MathLib::Min<size_t>(pair.second + rankIncreaser, pair.first.multiplier.GetSize()));
                    multiplier = 1;
                    rankIncreaser = 0;
                    break;
                }
                case '1' ... '9': {
                    update = true;
                    const size_t index = event.key - '1';
                    if (score < consumables[index].cost) break;
                    score -= consumables[index].cost;
                    switch (consumables[index].type) {
                        case Consumable::Type::RewardMultiplier: {
                            multiplier = consumables[index].value;
                            break;
                        }
                        case Consumable::Type::BetIncreaser: {
                            ssize_t tmp = bet + consumables[index].value;
                            if (!tmp) tmp = bet;
                            if (tmp > 10000) tmp = 10000;
                            bet = tmp;
                            break;
                        }
                        case Consumable::Type::RewardRankIncreaser: {
                            rankIncreaser = consumables[index].value;
                            break;
                        }
                    }
                    break;
                }
            }
        }
        specialTime += deltaTime;
    }
}