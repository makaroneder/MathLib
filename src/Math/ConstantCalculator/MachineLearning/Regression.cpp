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

#include "Regression.hpp"
#include <Interfaces/FunctionT.hpp>

Formula MakeMeanSquaredError(const MathLib::Sequence<DataPoint>& dataSet, const MathLib::Function<Formula, Formula>& function) {
    const size_t size = dataSet.GetSize();
    Formula ret = MathLib::RationalNumber();
    for (size_t i = 0; i < size; i++) {
        const DataPoint data = dataSet.At(i);
        const Formula tmp = Formula::MakeSub(data.output, function(data.input));
        ret = Formula::MakeAdd(ret, Formula::MakeSquare(tmp));
    }
    return Formula::MakeDiv(ret, MathLib::RationalNumber(MathLib::NaturalNumber::FromT<size_t>(size)));
}
Formula MakePolynomial(const MathLib::Sequence<Formula>& coefficients, const Formula& variable) {
    const size_t size = coefficients.GetSize();
    Formula ret = MathLib::RationalNumber();
    Formula mul = MathLib::RationalNumber(MathLib::NaturalNumber::FromT<uint8_t>(1));
    for (size_t i = size; i; i--) {
        ret = Formula::MakeAdd(ret, Formula::MakeMul(coefficients.At(i - 1), mul));
        mul = Formula::MakeMul(mul, variable);
    }
    return ret;
}
Regression::Regression(const MathLib::RationalNumber& learningRate, const MathLib::Sequence<DataPoint>& dataSet, const MathLib::Sequence<MathLib::String>& coefficients, const MathLib::Function<Formula, const MathLib::Sequence<Formula>&, const Formula&>& function) : learningRate(learningRate), weights(), derivatives(), function(function) {
    const size_t size = coefficients.GetSize();
    MathLib::Array<Formula> coeffs = size;
    weights = size;
    for (size_t i = 0; i < size; i++) {
        coeffs.At(i) = coefficients.At(i);
        weights.At(i) = MathLib::DictionaryElement<MathLib::String, Formula>(coeffs.At(i).name, Formula(MathLib::RationalNumber()));
    }
    MakeMeanSquaredError(dataSet, MathLib::MakeFunctionT<Formula, Formula>([&coeffs, &function](Formula variable) -> Formula {
        return function(coeffs, variable);
    })).Evaluate(derivatives);
}
MathLib::String Regression::ToString(const MathLib::Sequence<char>& padding) const {
    const MathLib::String padd = MathLib::CollectionToString(padding);
    const MathLib::String padd2 = padd + '\t';
    MathLib::String ret = "{\n"_M + padd2 + "Learning rate: " + learningRate.ToString() + '\n';
    ret += padd2 + "Weights: " + weights.ToString(padd2) + '\n';
    ret += padd2 + "Derivatives: " + derivatives.ToString(padd2) + '\n';
    return ret + padd + '}';
}
bool Regression::Learn(void) {
    MathLib::Dictionary<MathLib::String, Formula> tmp;
    for (MathLib::DictionaryElement<MathLib::String, Formula>& weight : weights) {
        const Formula derivative = derivatives.Get(weight.GetKey()).GetOr(MathLib::RationalNumber()).Substitute(weights).Evaluate(tmp);
        if (derivative.type != Formula::Type::Constant) return false;
        weight.value.value -= learningRate * derivative.value;
    }
    return true;
}
Formula Regression::Predict(const Formula& variable) const {
    const size_t size = weights.GetSize();
    MathLib::Array<Formula> values = size;
    for (size_t i = 0; i < size; i++) values.At(i) = weights.At(i).value;
    return function(values, variable);
}