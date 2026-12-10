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

#include "X86State.hpp"

namespace MathLib {
    X86State::X86State(X86Flags flags, Register ip) : flags(flags), ip(ip), a(0), b(0), c(0), d(0), si(0), di(0), sp(0), bp(0), r8(0), r9(0), r10(0), r11(0), r12(0), r13(0), r14(0), r15(0) {}
    String X86State::ToString(const Sequence<char>& padding) const {
        String ret = flags.carry ? "CF" : "";
        ret += flags.parity ? (String(ret.IsEmpty() ? "" : ", ") + "PF") : "";
        ret += flags.auxiliaryCarry ? (String(ret.IsEmpty() ? "" : ", ") + "AF") : "";
        ret += flags.zero ? (String(ret.IsEmpty() ? "" : ", ") + "ZF") : "";
        ret += flags.sign ? (String(ret.IsEmpty() ? "" : ", ") + "SF") : "";
        ret += flags.trap ? (String(ret.IsEmpty() ? "" : ", ") + "TF") : "";
        ret += flags.interruptEnable ? (String(ret.IsEmpty() ? "" : ", ") + "IF") : "";
        ret += flags.direction ? (String(ret.IsEmpty() ? "" : ", ") + "DF") : "";
        ret += flags.overflow ? (String(ret.IsEmpty() ? "" : ", ") + "OF") : "";
        ret += flags.resume ? (String(ret.IsEmpty() ? "" : ", ") + "RF") : "";
        ret += flags.virtual8086 ? (String(ret.IsEmpty() ? "" : ", ") + "VM") : "";
        ret += flags.alignmentCheck ? (String(ret.IsEmpty() ? "" : ", ") + "AC") : "";
        ret += flags.virtualInterrupt ? (String(ret.IsEmpty() ? "" : ", ") + "VIF") : "";
        ret += flags.virtualInterruptPending ? (String(ret.IsEmpty() ? "" : ", ") + "VIP") : "";
        ret += flags.id ? (String(ret.IsEmpty() ? "" : ", ") + "ID") : "";
        ret = "{\n"_M + padding + "\tFlags: " + (ret.IsEmpty() ? "none" : ret) + '\n';
        ret += CollectionToString(padding) + "\tIP = " + ip.ToString() + '\n';
        ret += CollectionToString(padding) + "\tCS = " + cs.ToString() + '\n';
        ret += CollectionToString(padding) + "\tDS = " + ds.ToString() + '\n';
        ret += CollectionToString(padding) + "\tES = " + es.ToString() + '\n';
        ret += CollectionToString(padding) + "\tFS = " + fs.ToString() + '\n';
        ret += CollectionToString(padding) + "\tGS = " + gs.ToString() + '\n';
        ret += CollectionToString(padding) + "\tSS = " + ss.ToString() + '\n';
        ret += CollectionToString(padding) + "\tSP = " + sp.ToString() + '\n';
        ret += CollectionToString(padding) + "\tBP = " + bp.ToString() + '\n';
        ret += CollectionToString(padding) + "\tA = " + a.ToString() + '\n';
        ret += CollectionToString(padding) + "\tB = " + b.ToString() + '\n';
        ret += CollectionToString(padding) + "\tC = " + c.ToString() + '\n';
        ret += CollectionToString(padding) + "\tD = " + d.ToString() + '\n';
        ret += CollectionToString(padding) + "\tSI = " + si.ToString() + '\n';
        ret += CollectionToString(padding) + "\tDI = " + di.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR8 = " + r8.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR9 = " + r9.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR10 = " + r10.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR11 = " + r11.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR12 = " + r12.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR13 = " + r13.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR14 = " + r14.ToString() + '\n';
        ret += CollectionToString(padding) + "\tR15 = " + r15.ToString() + '\n';
        return ret + padding + '}';
    }
}