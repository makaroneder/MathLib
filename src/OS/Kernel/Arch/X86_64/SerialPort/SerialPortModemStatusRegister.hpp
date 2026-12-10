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

#ifdef __x86_64__
#ifndef SerialPortModemStatusRegister_H
#define SerialPortModemStatusRegister_H

struct SerialPortModemStatusRegister {
    bool clearToSendChanged : 1;
    bool dataSetReadyChanged : 1;
    bool trailingEdgeOfRingIndicator : 1;
    bool dataCarrierDetectChanged : 1;
    bool clearToSend : 1;
    bool dataSetReady : 1;
    bool ringIndicator : 1;
    bool dataCarrierDetect : 1;
} __attribute__((packed));

#endif
#endif