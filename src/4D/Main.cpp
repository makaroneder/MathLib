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

#include <EquationSolver/Preprocesor.hpp>
#include <EquationSolver/Optimizer.hpp>
#include <EquationSolver/Tokenizer.hpp>
#include <Geometry/Hyperrectangle.hpp>
#include <WindowManager.hpp>
#include <CommandLine.hpp>
#include <Defer.hpp>
#include <iostream>

template <typename T>
[[nodiscard]] MathLib::Array<T> GetArray(MathLib::Optimizer& optimizer, const MathLib::FunctionNode& func, size_t variable, const MathLib::Sequence<char>& value) {
    optimizer.variables.At(variable).value->value = MathLib::CollectionToString(value);
    MathLib::Node* tmp = optimizer.Optimize(func.body);
    const MathLib::Array<MathLib::complex_t> tmpArr = tmp->ToNumber();
    MathLib::Array<T> ret = MathLib::Array<T>(tmpArr.GetSize());
    for (size_t i = 0; i < tmpArr.GetSize(); i++) ret.At(i) = (T)tmpArr.At(i);
    delete tmp;
    return ret;
}
[[nodiscard]] size_t FindVariable(const MathLib::Sequence<MathLib::Variable>& variables, const MathLib::Sequence<char>& name) {
    for (size_t i = 0; i < variables.GetSize(); i++)
        if (name == variables.At(i).name) return i;
    return SIZE_MAX;
}

#define AddFunction(vname, identifier)                                                                                                                                      \
    MathLib::FunctionNode vname = optimizer.GetFunction(identifier);                                                                                                        \
    size_t vname##Variable = FindVariable(optimizer.variables, vname.arguments.At(0).name);                                                                                 \
    if (vname##Variable == SIZE_MAX) {                                                                                                                                      \
        if (!optimizer.variables.Add(MathLib::Variable(vname.arguments.At(0).name, vname.arguments.At(0).dataType, '0'_M, true))) MathLib::Panic("Failed to add variable"); \
        vname##Variable = optimizer.variables.GetSize() - 1;                                                                                                                \
    }
#define FunctionToArray(name) const MathLib::Array<MathLib::num_t> name##Arr = GetArray<MathLib::num_t>(optimizer, name, name##Variable, time)

void Main(int argc, char** argv, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager) {
    MathLib::Renderer* renderer = windowManager.MakeRenderer("4D viewer", 800, 800);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    const MathLib::CommandLine cmdLine = MathLib::CommandLine(argc, (const char**)argv);
    MathLib::Node* root = MathLib::Tokenize(MathLib::Preproces(fs, cmdLine.GetEntry("program"_M).Get("No program specified")));
    #ifdef Debug
    std::cout << "Generated nodes:\n" << *root << std::endl;
    #endif
    MathLib::Optimizer optimizer = MathLib::Optimizer();
    MathLib::Node* optimizedRoot = optimizer.Optimize(root);
    delete root;
    #ifdef Debug
    std::cout << "Optimized nodes:\n" << *optimizedRoot << std::endl;
    #endif
    delete optimizedRoot;
    optimizer.runtime = true;
    AddFunction(position, "p"_M)
    AddFunction(size, "s"_M)
    AddFunction(rotation, "r"_M)
    AddFunction(color, "c"_M)
    const MathLib::num_t startTime = MathLib::GetTime();
    bool pause = false;
    while (true) {
        if (!pause) {
            const MathLib::String time = MathLib::ToString(MathLib::GetTime() - startTime);
            FunctionToArray(position);
            FunctionToArray(size);
            FunctionToArray(rotation);
            FunctionToArray(color);
            renderer->Fill(0);
            renderer->DrawShape<MathLib::num_t>(MathLib::Hyperrectangle<MathLib::num_t>(MathLib::matrix_t(positionArr.GetSize(), 1, positionArr), MathLib::matrix_t(sizeArr.GetSize(), 1, sizeArr)), MathLib::matrix_t(rotationArr.GetSize(), 1, rotationArr), MathLib::Color::FromVector<MathLib::num_t>(MathLib::matrix_t(colorArr.GetSize(), 1, colorArr)).hex);
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::KeyPressed && event.pressed && event.key == ' ') pause = !pause;
    }
    optimizer.Destroy();
}