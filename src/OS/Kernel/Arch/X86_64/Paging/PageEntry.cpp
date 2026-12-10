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
#include "PageEntry.hpp"

PageEntry::PageEntry(void) : present(false), writable(false), user(false), writeThrough(false), disableCache(false), accessed(false), dirty(false), largePage(false), global(false), osSpecific1(0), address(0), osSpecific2(0), protectionKey(0), noExecute(false) {}
PageEntry::PageEntry(uintptr_t address, bool writable, bool executable, bool largePage) : present(true), writable(writable), user(true), writeThrough(false), disableCache(false), accessed(false), dirty(false), largePage(largePage), global(false), osSpecific1(0), address(address >> 12), osSpecific2(0), protectionKey(0), noExecute(!executable) {}

#endif