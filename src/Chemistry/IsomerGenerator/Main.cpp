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

#include <Chemistry/ChemicalElement.hpp>
#include <Graph/Tree.hpp>
#include <String.hpp>
#include <Logger.hpp>
#include <JSON.hpp>

MathLib::Pair<MathLib::String, size_t> symbols[] = {
    MathLib::Pair<MathLib::String, size_t>("H", 1),
    MathLib::Pair<MathLib::String, size_t>("C", 4),
    MathLib::Pair<MathLib::String, size_t>("CC", 3),
    MathLib::Pair<MathLib::String, size_t>("CCC", 2),
};
size_t uniqueName = 0;
[[nodiscard]] MathLib::String MakeUniqueName(void) {
    return MathLib::ToString(uniqueName++, 10);
}
[[nodiscard]] MathLib::Array<MathLib::Tree<size_t>> CreateConnections(const MathLib::Tree<size_t>& connection, size_t firstFreeConnection) {
    MathLib::Array<MathLib::Tree<size_t>> ret;
    const size_t size = connection.children.GetSize();
    if (firstFreeConnection != symbols[connection.data].second - size) {
        MathLib::Tree<size_t> tmp = connection;
        if (!tmp.Add(MathLib::Tree<size_t>(MakeUniqueName(), 1)) || !ret.Add(tmp)) return MathLib::Array<MathLib::Tree<size_t>>();
    }
    MathLib::Array<size_t> done;
    for (size_t i = 0; i < size; i++) {
        bool found = false;
        for (const size_t& j : done) {
            if (connection.children.AtUnsafe(i) != connection.children.AtUnsafe(j)) continue;
            found = true;
            break;
        }
        if (found) continue;
        if (!done.Add(i)) return MathLib::Array<MathLib::Tree<size_t>>();
        const MathLib::Array<MathLib::Tree<size_t>> tmp = CreateConnections(connection.children.AtUnsafe(i), 1);
        for (const MathLib::Tree<size_t>& x : tmp) {
            MathLib::Tree<size_t> tmp = connection;
            tmp.children.AtUnsafe(i) = x;
            if (!ret.Add(tmp)) return MathLib::Array<MathLib::Tree<size_t>>();
        }
    }
    return ret;
}
[[nodiscard]] bool AddHydrogens(MathLib::Tree<size_t>& connection, size_t firstFreeConnection) {
    const size_t iters = symbols[connection.data].second - connection.children.GetSize() - firstFreeConnection;
    for (size_t i = 0; i < iters; i++)
        if (!connection.Add(MathLib::Tree<size_t>(MakeUniqueName(), 0))) return false;
    for (MathLib::Tree<size_t>& conn : connection.children)
        if (!AddHydrogens(conn, 1)) return false;
    return true;
}
[[nodiscard]] MathLib::Array<MathLib::Tree<size_t>> CreateComponent(const MathLib::Tree<size_t>& initialTree, size_t atoms) {
    const size_t start = initialTree.GetSize();
    if (atoms < start) return MathLib::Array<MathLib::Tree<size_t>>();
    MathLib::Array<MathLib::Tree<size_t>> ret = MathLib::MakeArray<MathLib::Tree<size_t>>(initialTree);
    for (size_t i = start; i < atoms; i++) {
        MathLib::Array<MathLib::Tree<size_t>> swap = MathLib::Array<MathLib::Tree<size_t>>();
        for (MathLib::Tree<size_t>& root : ret) {
            const MathLib::Array<MathLib::Tree<size_t>> tmp = CreateConnections(root, 0);
            for (const MathLib::Tree<size_t>& x : tmp)
                if (!swap.Add(x)) return MathLib::Array<MathLib::Tree<size_t>>();
        }
        ret = swap;
    }
    MathLib::Array<MathLib::Tree<size_t>> reduced;
    for (const MathLib::Tree<size_t>& root1 : ret) {
        bool found = false;
        for (const MathLib::Tree<size_t>& root2 : reduced) {
            const MathLib::Expected<bool> tmp = root1 == root2;
            if (!tmp.HasValue()) return MathLib::Array<MathLib::Tree<size_t>>();
            if (tmp.Get()) {
                found = true;
                break;
            }
        }
        if (!found && !reduced.Add(root1)) return MathLib::Array<MathLib::Tree<size_t>>();
    }
    for (MathLib::Tree<size_t>& root : reduced)
        if (!AddHydrogens(root, 0)) return MathLib::Array<MathLib::Tree<size_t>>();
    return reduced;
}
[[nodiscard]] bool IsLinear(const MathLib::Tree<size_t>& tree) {
    MathLib::String noChildSymbol = "";
    MathLib::String childSymbol = "";
    for (const MathLib::Tree<size_t>& child : tree.children) {
        if (child.children.GetSize()) {
            if (childSymbol.GetSize()) return false;
            childSymbol = symbols[child.data].first;
            continue;
        }
        if (noChildSymbol.IsEmpty()) noChildSymbol = symbols[child.data].first;
        else if (noChildSymbol != symbols[child.data].first) return false;
    }
    return true;
}
[[nodiscard]] MathLib::String ChildToString(const MathLib::Pair<MathLib::String, size_t>& child) {
    if (child.second == 1) return child.first;
    return MathLib::ToString(child.second, 10) + '(' + child.first + ')';
}
[[nodiscard]] MathLib::String ToChemicalString(const MathLib::Tree<size_t>& tree, const MathLib::Sequence<char>& padding = ""_M) {
    const MathLib::String padd = MathLib::CollectionToString(padding);
    MathLib::String ret = symbols[tree.data].first;
    if (tree.children.IsEmpty()) return ret;
    const bool isLinear = IsLinear(tree);
    MathLib::Pair<MathLib::String, size_t> tmp = MathLib::Pair<MathLib::String, size_t>("", 0);
    for (const MathLib::Tree<size_t>& child : tree.children) {
        if (!child.children.IsEmpty()) continue;
        if (tmp.first.IsEmpty()) tmp.first = symbols[child.data].first;
        else if (tmp.first != symbols[child.data].first) continue;
        tmp.second++;
    }
    if (tmp.first.GetSize()) {
        ret += tmp.first + (tmp.second == 1 ? "" : MathLib::ToString(tmp.second, 10));
        if (tmp.second == tree.children.GetSize()) return ret;
    }
    MathLib::Array<MathLib::Pair<MathLib::String, size_t>> children;
    for (const MathLib::Tree<size_t>& child : tree.children) {
        if (symbols[child.data].first == tmp.first) continue;
        if (isLinear) {
            ret += '-'_M + ToChemicalString(child, padd);
            continue;
        }
        const MathLib::String tmp = ToChemicalString(child, padd + '\t');
        bool found = false;
        for (MathLib::Pair<MathLib::String, size_t>& x : children) {
            if (x.first != tmp) continue;
            x.second++;
            found = true;
            break;
        }
        if (!found && !children.Add(MathLib::Pair<MathLib::String, size_t>(tmp, 1))) return "";
    }
    if (isLinear) return ret;
    if (children.GetSize() == 1) return ret + '-' + ChildToString(children.AtUnsafe(0));
    size_t index = SIZE_MAX;
    size_t length = 0;
    for (size_t i = 0; i < children.GetSize(); i++) {
        if (children.AtUnsafe(i).first.Contains('(')) continue;
        const size_t tmp = children.AtUnsafe(i).first.GetSize();
        if (length >= tmp) continue;
        length = tmp;
        index = i;
    }
    if (index != SIZE_MAX) {
        MathLib::Array<MathLib::String> split = MathLib::Split(children.AtUnsafe(index).first, '-'_M, false);
        if (!split.Reverse()) return "";
        MathLib::String tmp;
        for (size_t i = 0; i < split.GetSize(); i++) {
            if (i) tmp += '-';
            tmp += split.AtUnsafe(i);
        }
        ret = ChildToString(MathLib::Pair<MathLib::String, size_t>(tmp, children.AtUnsafe(index).second)) + '-' + ret;
        if (children.GetSize() == 2) return ret + '-' + ChildToString(children.AtUnsafe(!index));
    }
    ret += ": {\n";
    for (size_t i = 0; i < children.GetSize(); i++) {
        if (i == index) continue;
        ret += padd + '\t' + ChildToString(children.AtUnsafe(i)) + '\n';
    }
    return ret + padding + '}';
}
void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <input file>");
    const MathLib::num_t start = MathLib::GetTime();
    MathLib::JSON inputs;
    if (!inputs.LoadFromPath(fs, MathLib::String(argv[1]))) MathLib::Panic("Failed to load input file");
    for (const MathLib::JSON& input : inputs) {
        const MathLib::num_t start = MathLib::GetTime();
        const size_t atoms = MathLib::StringToNumber(input.GetChild("atoms"_M).Get("No atoms provided").GetValue());
        const MathLib::String type = input.GetChild("type"_M).Get("No type provided").GetValue();
        MathLib::Tree<size_t> initialTree;
        if (type == "alkane") initialTree = MathLib::Tree<size_t>(MakeUniqueName(), 1);
        else if (type == "alkene") initialTree = MathLib::Tree<size_t>(MakeUniqueName(), 2, MathLib::Tree<size_t>(MakeUniqueName(), 2));
        else if (type == "alkyne") initialTree = MathLib::Tree<size_t>(MakeUniqueName(), 3, MathLib::Tree<size_t>(MakeUniqueName(), 3));
        else MathLib::Panic("Unknown type");
        const MathLib::Array<MathLib::Tree<size_t>> connections = CreateComponent(initialTree, atoms);
        for (const MathLib::Tree<size_t>& root : connections) {
            LogString(ToChemicalString(root));
            LogChar('\n');
        }
        LogChar('\n');
        LogString("Type: ");
        LogString(type);
        LogChar('\n');
        LogString("Atoms: ");
        LogString(MathLib::ToString(atoms, 10));
        LogChar('\n');
        LogString("Isomers: ");
        LogString(MathLib::ToString(connections.GetSize(), 10));
        LogChar('\n');
        LogString("Time: ");
        LogString(MathLib::ToString(MathLib::GetTime() - start));
        LogChar('\n');
        if (inputs.GetChildrenCount() != 1) LogString("--------------\n");
    }
    if (inputs.GetChildrenCount() == 1) return;
    LogString("Time: ");
    LogString(MathLib::ToString(MathLib::GetTime() - start));
    LogChar('\n');
}