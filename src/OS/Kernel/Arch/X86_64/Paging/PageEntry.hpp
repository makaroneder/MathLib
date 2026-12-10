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
#ifndef PageEntry_H
#define PageEntry_H
#include <stdint.h>

struct PageEntry {
    bool present : 1;
    bool writable : 1;
    bool user : 1;
    bool writeThrough : 1;
    bool disableCache : 1;
    bool accessed : 1;
    bool dirty : 1;
    bool largePage : 1;
    bool global : 1;
    uint8_t osSpecific1 : 3;
    uint64_t address : 40;
    uint8_t osSpecific2 : 7;
    uint8_t protectionKey : 4;
    bool noExecute : 1;

    PageEntry(void);
    PageEntry(uintptr_t address, bool writable, bool executable, bool largePage);
} __attribute__((packed));

#endif
#endif