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

#ifndef Circuit_H
#define Circuit_H
#include "Gate/Gate.hpp"
#include "CircuitConnection.hpp"
#include <Interfaces/Dictionary.hpp>
#include <Graph/Network.hpp>
#include <Bitmap.hpp>

struct Circuit : Gate, MathLib::Printable {
    Circuit(void);
    virtual ~Circuit(void) override;
    [[nodiscard]] bool SetOutput(size_t out);
    [[nodiscard]] size_t Add(Gate* element);
    [[nodiscard]] bool Add(const MathLib::Edge& edge, size_t bit);
    [[nodiscard]] size_t Add(Gate* element, const MathLib::Sequence<CircuitConnection>& inputs);
    [[nodiscard]] virtual MathLib::Bitmap Update(const MathLib::Sequence<bool>& inputData) override;
    [[nodiscard]] virtual MathLib::String ToString(const MathLib::Sequence<char>& padding = ""_M) const override;

    private:
    [[nodiscard]] MathLib::Bitmap Update(size_t element, MathLib::Dictionary<size_t, MathLib::Bitmap>& cache);

    MathLib::Network<Gate*, size_t> network;
    size_t output;
};

#endif