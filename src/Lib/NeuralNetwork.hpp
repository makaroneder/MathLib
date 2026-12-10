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

#ifndef MathLib_NeuralNetwork_H
#define MathLib_NeuralNetwork_H
#include "Math/Matrix.hpp"
#include "Math/Sigmoid.hpp"
#include "Math/Trigonometry.hpp"

namespace MathLib {
    template <typename T>
    struct NeuralNetwork;
    template <typename T>
    struct NeuralNetwork : Printable, Saveable, Comparable<NeuralNetwork<T>> {
        enum class ActivationFunction : uint8_t {
            None,
            Sigmoid,
            Tanh,
            ReLU,
            LeakyReLU,
        } activation;
        NeuralNetwork<T>(void) : activation(ActivationFunction::None) {}
        NeuralNetwork<T>(ActivationFunction activation, const Sequence<size_t>& arch) : activation(activation) {
            const size_t c = arch.GetSize();
            if (!c) Panic("Invalid architecture size");
            count = c - 1;
            if (!as.Add(Matrix<T>(arch.At(0), 1))) Panic("Failed to allocate input neuron");
            for (size_t i = 1; i < c; i++) {
                if (!ws.Add(Matrix<T>(arch.At(i), as.At(i - 1).GetWidth()))) Panic("Failed to allocate weight");
                if (!bs.Add(Matrix<T>(arch.At(i), 1))) Panic("Failed to allocate bias");
                if (!as.Add(Matrix<T>(arch.At(i), 1))) Panic("Failed to allocate neuron");
            }
        }
        [[nodiscard]] size_t GetCount(void) const {
            return count;
        }
        [[nodiscard]] Matrix<T>& GetInput(void) {
            return as.At(0);
        }
        [[nodiscard]] Matrix<T> GetInput(void) const {
            return as.At(0);
        }
        [[nodiscard]] Matrix<T>& GetOutput(void) {
            return as.At(count);
        }
        [[nodiscard]] Matrix<T> GetOutput(void) const {
            return as.At(count);
        }
        void Fill(const T& x) {
            for (size_t i = 0; i < count; i++) {
                ws.At(i).Fill(x);
                bs.At(i).Fill(x);
                as.At(i).Fill(x);
            }
            GetOutput().Fill(x);
        }
        void Random(const T& min, const T& max) {
            for (size_t i = 0; i < count; i++) {
                ws.At(i).Random(min, max);
                bs.At(i).Random(min, max);
            }
        }
        [[nodiscard]] bool Forward(void) {
            Function<T, T>* activationFunc = nullptr;
            switch (activation) {
                case ActivationFunction::None: {
                    activationFunc = AllocFunctionT<T, T>([](T x) -> T {
                        return x;
                    });
                    break;
                }
                case ActivationFunction::Sigmoid: {
                    activationFunc = AllocFunctionT<T, T>([](T x) -> T {
                        return Sigmoid<T>(x);
                    });
                    break;
                }
                case ActivationFunction::Tanh: {
                    activationFunc = AllocFunctionT<T, T>([](T x) -> T {
                        return HyperbolicTan<T>(x);
                    });
                    break;
                }
                case ActivationFunction::ReLU: {
                    activationFunc = AllocFunctionT<T, T>([](T x) -> T {
                        return x > 0 ? x : x;
                    });
                    break;
                }
                case ActivationFunction::LeakyReLU: {
                    activationFunc = AllocFunctionT<T, T>([](T x) -> T {
                        return x > 0 ? x : x * eps;
                    });
                    break;
                }
                default: return false;
            }
            if (!activationFunc) return false;
            for (size_t i = 0; i < count; i++) {
                const Expected<Matrix<T>> tmp = as.At(i).MultiplyAddTransform(ws.At(i), bs.At(i), *activationFunc);
                if (!tmp.HasValue()) {
                    delete activationFunc;
                    return false;
                }
                as.At(i + 1) = tmp.Get();
            }
            delete activationFunc;
            return true;
        }
        [[nodiscard]] Matrix<T> Run(const Sequence<T>& input) {
            const size_t size = input.GetSize();
            for (size_t i = 0; i < size; i++) GetInput().At(i, 0) = input.At(i);
            return Forward() ? GetOutput() : Matrix<T>();
        }
        [[nodiscard]] T Cost(const Matrix<T>& input, const Matrix<T>& output) {
            if (input.GetHeight() != output.GetHeight() || output.GetWidth() != GetOutput().GetWidth()) return nan;
            T ret = 0;
            for (size_t y = 0; y < input.GetHeight(); y++) {
                GetInput() = input.GetRow(y);
                if (!Forward()) return nan;
                for (size_t x = 0; x < output.GetWidth(); x++) ret += Pow(GetOutput().At(x, 0) - output.At(x, y), 2);
            }
            return ret / input.GetHeight();
        }
        [[nodiscard]] NeuralNetwork<T> FiniteDiff(const Matrix<T>& input, const Matrix<T>& output, const T& eps_ = eps) {
            const T cost = Cost(input, output);
            NeuralNetwork<T> ret = *this;
            for (size_t i = 0; i < count; i++) {
                for (size_t y = 0; y < ws.At(i).GetHeight(); y++) {
                    for (size_t x = 0; x < ws.At(i).GetWidth(); x++) {
                        const T saved = ws.At(i).At(x, y);
                        ws.At(i).At(x, y) += eps_;
                        ret.ws.At(i).At(x, y) = (Cost(input, output) - cost) / eps_;
                        ws.At(i).At(x, y) = saved;
                    }
                }
                for (size_t y = 0; y < bs.At(i).GetHeight(); y++) {
                    for (size_t x = 0; x < bs.At(i).GetWidth(); x++) {
                        const T saved = bs.At(i).At(x, y);
                        bs.At(i).At(x, y) += eps_;
                        ret.bs.At(i).At(x, y) = (Cost(input, output) - cost) / eps_;
                        bs.At(i).At(x, y) = saved;
                    }
                }
            }
            return ret;
        }
        [[nodiscard]] Expected<NeuralNetwork<T>> Backprop(const Matrix<T>& input, const Matrix<T>& output) {
            if (input.GetHeight() != output.GetHeight() || GetOutput().GetWidth() != output.GetWidth()) return Expected<NeuralNetwork<T>>();
            NeuralNetwork<T> ret = *this;
            ret.Fill(0);
            for (size_t i = 0; i < input.GetHeight(); i++) {
                GetInput() = input.GetRow(i);
                if (!Forward()) return Expected<NeuralNetwork<T>>();
                for (size_t j = 0; j <= count; j++) ret.as.At(j).Fill(0);
                for (size_t j = 0; j < output.GetWidth(); j++) ret.GetOutput().At(j, 0) = GetOutput().At(j, 0) - output.At(j, i);
                for (size_t l = count; l > 0; l--) {
                    for (size_t j = 0; j < as.At(l).GetWidth(); j++) {
                        const T a = as.At(l).At(j, 0);
                        const T da = ret.as.At(l).At(j, 0);
                        const T qa = ActivationDerivate(a);
                        ret.bs.At(l - 1).At(j, 0) += 2 * da * qa;
                        for (size_t k = 0; k < as.At(l - 1).GetWidth(); k++) {
                            const T w = ws.At(l - 1).At(j, k);
                            ret.ws.At(l - 1).At(j, k) += 2 * da * qa * as.At(l - 1).At(k, 0);
                            ret.as.At(l - 1).At(k, 0) += 2 * da * qa * w;
                        }
                    }
                }
            }
            for (size_t i = 0; i < ret.count; i++) {
                ret.ws.At(i) /= input.GetHeight();
                ret.bs.At(i) /= input.GetHeight();
            }
            return Expected<NeuralNetwork<T>>(ret);
        }
        void Learn(const NeuralNetwork<T>& diff, T rate) {
            for (size_t i = 0; i < count; i++) {
                ws.At(i) -= diff.ws.At(i) * rate;
                bs.At(i) -= diff.bs.At(i) * rate;
            }
        }
        [[nodiscard]] virtual String ToString(const Sequence<char>& padding = ""_M) const override {
            String ret = CollectionToString(padding) + "a[0] = " + GetInput().ToString() + '\n';
            for (size_t i = 0; i < count; i++)
                ret += CollectionToString(padding) + "a[" + Formatter<size_t>::ToString(i + 1) + "] = " + as.At(i + 1).ToString() + '\n' + padding + "b[" + Formatter<size_t>::ToString(i) + "] = " + bs.At(i).ToString() + '\n' + padding + "w[" + Formatter<size_t>::ToString(i) + "] = " + ws.At(i).ToString() + '\n';
            return ret;
        }
        [[nodiscard]] virtual bool Save(Writable& file) const override {
            if (!file.Write<ActivationFunction>(activation) || !file.Write<size_t>(count) || !GetInput().Save(file)) return false;
            for (size_t i = 0; i < count; i++)
                if (!as.At(i + 1).Save(file) || !ws.At(i).Save(file) || !bs.At(i).Save(file)) return false;
            return true;
        }
        [[nodiscard]] virtual bool Load(Readable& file) override {
            if (!file.Read<ActivationFunction>(activation) || !file.Read<size_t>(count) || !as.Add(Matrix<T>()) || !GetInput().Load(file)) return false;
            for (size_t i = 0; i < count; i++)
                if (!as.Add(Matrix<T>()) || !ws.Add(Matrix<T>()) || !bs.Add(Matrix<T>()) || !as.At(i + 1).Load(file) || !ws.At(i).Load(file) || !bs.At(i).Load(file)) return false;
            return true;
        }
        [[nodiscard]] virtual bool Equals(const NeuralNetwork<T>& other) const override {
            return count == other.count && ws == other.ws && bs == other.bs;
        }

        private:
        [[nodiscard]] T ActivationDerivate(T y) {
            switch (activation) {
                case ActivationFunction::None: return 1;
                case ActivationFunction::Sigmoid: return y * (1 - y);
                case ActivationFunction::Tanh: return 1 - y * y;
                case ActivationFunction::ReLU: return y >= 0 ? 1 : 0;
                case ActivationFunction::LeakyReLU: return y >= 0 ? 1 : eps;
                default: return nan;
            }
        }

        size_t count;
        Array<Matrix<T>> ws;
        Array<Matrix<T>> bs;
        Array<Matrix<T>> as;
    };
}

#endif