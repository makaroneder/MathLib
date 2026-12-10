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
#include <Typedefs.hpp>
#include <Logger.hpp>
#include <Host.hpp>

struct CircuitState {
    MathLib::num_t voltage;
    MathLib::num_t current;

    CircuitState(MathLib::num_t voltage, MathLib::num_t current);
};
CircuitState::CircuitState(MathLib::num_t voltage, MathLib::num_t current) : voltage(voltage), current(current) {}
struct Circuit {
    virtual CircuitState GetState(CircuitState state) const = 0;
    virtual MathLib::num_t GetResistance(void) const = 0;
};
struct CircuitElement : Circuit {
    CircuitElement(MathLib::num_t resistance);
    virtual CircuitState GetState(CircuitState state) const override;
    virtual MathLib::num_t GetResistance(void) const override;

    private:
    MathLib::num_t resistance;
};
CircuitElement::CircuitElement(MathLib::num_t resistance) : resistance(resistance) {}
CircuitState CircuitElement::GetState(CircuitState state) const {
    return CircuitState(state.voltage - resistance * state.current, state.current);
}
MathLib::num_t CircuitElement::GetResistance(void) const {
    return resistance;
}
struct ParallelCircuit : Circuit {
    ParallelCircuit(const Circuit* a, const Circuit* b);
    virtual CircuitState GetState(CircuitState state) const override;
    virtual MathLib::num_t GetResistance(void) const override;

    private:
    const Circuit* a;
    const Circuit* b;
};
ParallelCircuit::ParallelCircuit(const Circuit* a, const Circuit* b) : a(a), b(b) {}
CircuitState ParallelCircuit::GetState(CircuitState state) const {
    const MathLib::num_t currentA = state.voltage / a->GetResistance();
    const MathLib::num_t currentB = state.voltage / b->GetResistance();
    if (!MathLib::FloatsEqual(state.current, currentA + currentB)) return CircuitState(MathLib::nan, MathLib::nan);
    const CircuitState stateA = a->GetState(CircuitState(state.voltage, currentA));
    const CircuitState stateB = b->GetState(CircuitState(state.voltage, currentB));
    if (!MathLib::FloatsEqual(stateA.voltage, stateB.voltage)) return CircuitState(MathLib::nan, MathLib::nan);
    return CircuitState(stateA.voltage, stateA.current + stateB.current);
}
MathLib::num_t ParallelCircuit::GetResistance(void) const {
    return 1 / (1 / a->GetResistance() + 1 / b->GetResistance());
}

struct SeriesCircuit : Circuit {
    SeriesCircuit(const Circuit* a, const Circuit* b);
    virtual CircuitState GetState(CircuitState state) const override;
    virtual MathLib::num_t GetResistance(void) const override;

    private:
    const Circuit* a;
    const Circuit* b;
};
SeriesCircuit::SeriesCircuit(const Circuit* a, const Circuit* b) : a(a), b(b) {}
CircuitState SeriesCircuit::GetState(CircuitState state) const {
    return b->GetState(a->GetState(state));
}
MathLib::num_t SeriesCircuit::GetResistance(void) const {
    return a->GetResistance() + b->GetResistance();
}

void Main(int, char**, MathLib::FileSystem&) {
    const MathLib::num_t voltage = 5;
    const CircuitElement a = 100;
    const CircuitElement b = 1000;
    const SeriesCircuit v = SeriesCircuit(&a, &b);
    const MathLib::num_t current = voltage / v.GetResistance();
    const CircuitState state = v.GetState(CircuitState(voltage, current));
    LogString("I : [");
    LogString(MathLib::ToString(current));
    LogString(", ");
    LogString(MathLib::ToString(state.current));
    LogString("]\n");
    LogString("V : [");
    LogString(MathLib::ToString(voltage));
    LogString(", ");
    LogString(MathLib::ToString(state.voltage));
    LogString("]\n");
}