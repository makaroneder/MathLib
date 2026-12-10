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

#ifndef MathLib_Math_Set_H
#define MathLib_Math_Set_H
#include "../Interfaces/Orderable.hpp"
#include "../Expected.hpp"

namespace MathLib {
    template <typename T>
    struct Set;
    template <typename T>
    struct Set : Collection<T>, Orderable<Set<T>> {
        template <typename F>
        friend struct Set;

        Set(void) {}
        Set(size_t size) : data(size) {}
        Set(const T& data) : data(MakeArray<T>(data)) {}
        Set(const Sequence<T>& data) : data(CollectionToArray<T>(data)) {}
        [[nodiscard]] virtual bool Add(const T& val) override {
            return data.Contains(val) ? true : data.Add(val);
        }
        [[nodiscard]] virtual bool Reset(void) override {
            return data.Reset();
        }
        [[nodiscard]] virtual T* GetValue(void) override {
            return data.GetValue();
        }
        [[nodiscard]] virtual const T* GetValue(void) const override {
            return data.GetValue();
        }
        [[nodiscard]] virtual size_t GetSize(void) const override {
            return data.GetSize();
        }
        [[nodiscard]] bool Contains(const T& x) const {
            return data.Contains(x);
        }
        [[nodiscard]] Array<T> GetData(void) const {
            return data;
        }
        [[nodiscard]] Expected<Set<T>> Negate(const Set<T>& universalSet) const {
            return universalSet - *this;
        }
        [[nodiscard]] Expected<Set<Set<T>>> PowerSet(void) const {
            if (data.IsEmpty()) return Expected<Set<Set<T>>>(Set<Set<T>>(MakeArray<Set<T>>(Set<T>())));
            Array<T> tmp = Array<T>(data.GetSize() - 1);
            for (size_t i = 0; i < tmp.GetSize(); i++) tmp.At(i) = data.At(i);
            const Expected<Set<Set<T>>> pow = Set<T>(tmp).PowerSet();
            if (!pow.HasValue()) return Expected<Set<Set<T>>>();
            const Set<T> rest = Set<T>(MakeArray<T>(data.At(data.GetSize() - 1)));
            Array<Set<T>> ret = pow.Get().GetData();
            const Array<Set<T>> powArr = pow.Get().GetData();
            for (size_t i = 0; i < powArr.GetSize(); i++) {
                const Expected<Set<T>> tmp = powArr.At(i) + rest;
                if (!tmp.HasValue() || !ret.Add(tmp.Get())) return Expected<Set<Set<T>>>();
            }
            return Set<Set<T>>(ret);
        }
        [[nodiscard]] Expected<Set<T>> SymetricDifference(const Set<T>& other) const {
            const Expected<Set<T>> tmp1 = *this + other;
            if (!tmp1.HasValue()) return Expected<Set<T>>();
            const Expected<Set<T>> tmp2 = *this * other;
            return tmp2.HasValue() ? tmp1.Get() - tmp2.Get() : Expected<Set<T>>();
        }
        [[nodiscard]] Expected<Set<Array<T>>> CartesianProduct(const Set<T>& other) const {
            Set<Array<T>> ret;
            for (const T& x : data) {
                Array<T> tmp = Array<T>(2);
                tmp.At(0) = x;
                for (const T& y : other.data) {
                    tmp.At(1) = y;
                    if (!ret.data.Add(tmp)) return Expected<Set<Array<T>>>();
                }
            }
            return ret;
        }
        [[nodiscard]] Expected<Set<Array<T>>> CartesianProduct(const Sequence<Set<T>>& others) const {
            if (others.IsEmpty()) return Expected<Set<Array<T>>>(Set<Array<T>>());
            Set<Array<T>> ret;
            const Expected<Set<Array<T>>> tmp = CartesianProduct(others.At(0));
            if (!tmp.HasValue()) return Expected<Set<Array<T>>>();
            ret = tmp.Get();
            for (size_t i = 1; i < others.GetSize(); i++) {
                Array<Array<T>> data = ret.GetData();
                for (WritableSequence<T>& x : data)
                    if (!x.Add(others.At(i))) return Expected<Set<Array<T>>>();
                ret = Set<Array<T>>(data);
            }
            return ret;
        }
        [[nodiscard]] Expected<Set<T>> operator+(const Set<T>& other) const {
            Set<T> ret = *this;
            for (const T& x : other.data)
                if (!ret.data.Contains(x) && !ret.data.Add(x)) return Expected<Set<T>>();
            return Expected<Set<T>>(ret);
        }
        [[nodiscard]] Expected<Set<T>> operator-(const Set<T>& other) const {
            Set<T> ret;
            for (const T& x : data)
                if (!other.data.Contains(x) && !ret.data.Add(x)) return Expected<Set<T>>();
            return Expected<Set<T>>(ret);
        }
        [[nodiscard]] Expected<Set<T>> operator*(const Set<T>& other) const {
            Set<T> ret;
            for (const T& x : data)
                if (other.data.Contains(x) && !ret.data.Add(x)) return Expected<Set<T>>();
            return Expected<Set<T>>(ret);
        }
        [[nodiscard]] virtual bool LessThanEqual(const Set<T>& other) const override {
            for (const T& x : data)
                if (!other.Contains(x)) return false;
            return true;
        }

        private:
        Array<T> data;
    };
    template <typename T>
    [[nodiscard]] String ToString(const Set<T>& set) {
        return MathLib::ToString<T>(set.GetData());
    }
}

#endif