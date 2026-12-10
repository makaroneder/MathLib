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
#ifndef SerialPortLineStatusRegister_H
#define SerialPortLineStatusRegister_H

struct SerialPortLineStatusRegister {
    bool dataReady : 1;
    bool overrunError : 1;
    bool parityError : 1;
    bool framingError : 1;
    bool breakIndicator : 1;
    bool transmitterEmpty : 1;
    bool transmitterIdle : 1;
    bool impendingError : 1;
} __attribute__((packed));

#endif
#endif